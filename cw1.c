#include<stdio.h>
#include<stdlib.h>
#include<limits.h>
#include<math.h>

struct matrix
{
    int numrow;
    int numcol;
    int *elements;
};
typedef struct matrix Matrix;

/*
Print an image to the console. 
image: an array stores the flattened image stored in row major order.
Height: the height of the image.
Width: the width of the image.
*/
void image2char(int image[], int Height, int Width)
{
    const char shades[] = " .:+*#"; // Light to dark ASCII shades
    const int num_shades = sizeof(shades) - 1;
    
    printf("\n"); // Start on new line
    for (int i = 0; i < Height; i++) {
        for (int j = 0; j < Width; j++) {
            // Get pixel value (assumed 0-255) and map to shade
            int pixel = image[i * Width + j];
            int shade_idx = pixel * (num_shades - 1) / 255;
            
            // Print character twice for more square aspect ratio
            printf("%c%c", shades[shade_idx], shades[shade_idx]);
        }
        printf("\n");
    }
    printf("\n");
}


/*
Read a matrix from file. Don't change it!
filename: the file that contains the matrix.
return: a matrix structure containing the matrix.
*/
Matrix read_matrix(char *filename)
{
    FILE *f = fopen(filename, "rb");
    if (!f) {
        fprintf(stderr, "Error: Could not open file '%s'\n", filename);
        exit(1);
    }

    // Read dimensions from file
    int numrow = getw(f);
    int numcol = getw(f);
    
    if (numrow <= 0 || numcol <= 0) {
        fprintf(stderr, "Error: Invalid dimensions in file '%s': %dx%d\n", 
                filename, numrow, numcol);
        fclose(f);
        exit(1);
    }

    // Allocate matrix with error checking
    int *elements = calloc(numrow * numcol, sizeof(int));
    if (!elements) {
        fprintf(stderr, "Error: Failed to allocate memory for matrix\n");
        fclose(f);
        exit(1);
    }

    Matrix M = {numrow, numcol, elements};

    // Read matrix elements
    for (int i = 0; i < M.numrow; i++) {
        for (int j = 0; j < M.numcol; j++) {
            int c = getc(f);
            if (c == EOF) {
                fprintf(stderr, "Error: Unexpected end of file while reading '%s'\n", 
                        filename);
                free(elements);
                fclose(f);
                exit(1);
            }
            M.elements[i*numcol + j] = c;
        }
    }

    fclose(f);
    return M;
}

/*
Retrieve an element from a matrix.
M: the matrix.
i,j: the row and column of the element.
return: the element at row i and column j.
*/
int get_elem(Matrix M, int i, int j)
{
    return M.elements[i * M.numcol + j];
}

/*
Assign value to an element in a matrix.
M: the matrix.
i,j: the row and column of the element.
value: the value to be assigned.
*/
void set_elem(Matrix M, int i, int j, int value)
{
    M.elements[i * M.numcol + j] = value;
}

// dot product of two column vectors
int dot(Matrix A, Matrix B)
{
    int sum = 0;
    for (int i = 0; i < A.numrow; i++)
    {
        sum += get_elem(A, i, 0) * get_elem(B, i, 0);
    }
    return sum;
}

// update the weight vector beta, see the courswork description
void update(Matrix u, Matrix beta, int y)
{
    // Calculate dot product: beta · u
    int dot_product = dot(beta, u);
    
    // If y * (beta·u) <= 0, prediction is wrong, update weights
    if (y * dot_product <= 0)
    {
        // Update rule: beta = beta + y * u
        for (int i = 0; i < beta.numrow; i++)
        {
            int current_val = get_elem(beta, i, 0);
            int u_val = get_elem(u, i, 0);
            set_elem(beta, i, 0, current_val + y * u_val);
        }
    }
}

void print(Matrix M)
{
    // matrix printing, see lab 8
    for (int i = 0; i < M.numrow; i++)
    {
        for (int j = 0; j < M.numcol; j++)
        {
            printf("%d ", get_elem(M, i, j));
        }
        printf("\n");
    }
}

int main(void) {
    // Read the training and test data
    Matrix X = read_matrix("X.matrix");  // Training images
    Matrix Y = read_matrix("Y.matrix");  // Training labels
    Matrix T = read_matrix("T.matrix");  // Test images
    
    // ========== PART III: TRAINING ==========
    
    // Step 1: Create beta matrix (convert Y to +1/-1)
    Matrix beta;
    beta.numrow = Y.numrow;
    beta.numcol = 1;
    beta.elements = (int*)calloc(beta.numrow * beta.numcol, sizeof(int));
    if (!beta.elements) {
        fprintf(stderr, "Error: Failed to allocate memory for beta matrix\n");
        free(X.elements);
        free(Y.elements);
        free(T.elements);
        exit(1);
    }
    
    for (int i = 0; i < Y.numrow; i++)
    {
        if (get_elem(Y, i, 0) == 1)
        {
            set_elem(beta, i, 0, 1);   // Is digit 1
        }
        else
        {
            set_elem(beta, i, 0, -1);  // Not digit 1
        }
    }
    
    // Step 2: Create weight vector w (initialized to zeros)
    Matrix w;
    w.numrow = X.numcol + 1;  // +1 for bias term
    w.numcol = 1;
    w.elements = (int*)calloc(w.numrow * w.numcol, sizeof(int));
    if (!w.elements) {
        fprintf(stderr, "Error: Failed to allocate memory for weight vector\n");
        free(X.elements);
        free(Y.elements);
        free(T.elements);
        free(beta.elements);
        exit(1);
    }
    
    // Step 3: Training loop - repeat 100 times
    printf("\nTraining perceptron...\n");
    for (int epoch = 0; epoch < 100; epoch++)
    {
        // For each training image
        for (int i = 0; i < X.numrow; i++)
        {
            // Create augmented vector u: [1, image_pixels...]
            Matrix u;
            u.numrow = X.numcol + 1;
            u.numcol = 1;
            u.elements = (int*)malloc(u.numrow * sizeof(int));
            if (!u.elements) {
                fprintf(stderr, "Error: Failed to allocate memory for temporary vector\n");
                free(X.elements);
                free(Y.elements);
                free(T.elements);
                free(beta.elements);
                free(w.elements);
                exit(1);
            }
            
            // First element is 1 (bias term)
            set_elem(u, 0, 0, 1);
            
            // Rest are image pixels
            for (int j = 0; j < X.numcol; j++)
            {
                set_elem(u, j + 1, 0, get_elem(X, i, j));
            }
            
            // Get the label for this image
            int y = get_elem(beta, i, 0);
            
            // Update weights using perceptron rule
            update(u, w, y);
            
            // Free temporary vector
            free(u.elements);
        }
        
        // Optional: print progress every 20 epochs
        if ((epoch + 1) % 20 == 0)
        {
            printf("Completed epoch %d/100\n", epoch + 1);
        }
    }
    printf("Training complete!\n\n");
    
    
    // ========== PART IV: TESTING ==========
    
    printf("Predictions for test set:\n");
    printf("------------------------\n");
    
    for (int i = 0; i < T.numrow; i++)
    {
        // Create augmented test vector
        Matrix u;
        u.numrow = T.numcol + 1;
        u.numcol = 1;
        u.elements = (int*)malloc(u.numrow * sizeof(int));
        
        // First element is 1 (bias term)
        set_elem(u, 0, 0, 1);
        
        // Rest are test image pixels
        for (int j = 0; j < T.numcol; j++)
        {
            set_elem(u, j + 1, 0, get_elem(T, i, j));
        }
        
        // Compute prediction: w · u
        int prediction = dot(w, u);
        
        // Output prediction
        printf("Test image %d: ", i);
        if (prediction > 0)
        {
            printf("1\n");
        }
        else
        {
            printf("not 1\n");
        }
        
        // Free temporary vector
        free(u.elements);
    }
    
    // Free all allocated memory
    free(beta.elements);
    free(w.elements);
    free(X.elements);
    free(Y.elements);
    free(T.elements);
    
    return 0;
}