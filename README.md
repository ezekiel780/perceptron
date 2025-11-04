# cw1 — Perceptron digit classifier

Small C program that trains a perceptron to detect the digit "1" from images stored as binary matrix files and prints predictions for a test set.

## What this does
- Reads training data `X.matrix` (images) and `Y.matrix` (labels) and test data `T.matrix` from the current directory.
- Trains a perceptron for 100 epochs.
- Prints whether each test image is classified as `1` or `not 1`.

## Requirements
- GCC (or any C compiler) supporting C99 or later.
- Standard C library (stdlib, stdio, math).
- The three binary matrix files present in the same directory as the executable: `X.matrix`, `Y.matrix`, `T.matrix`.

## How to build (PowerShell / Windows)
Open PowerShell, change into the `cw1` directory, then compile:

```powershell
cd C:\Users\DELL\Downloads\zip\cw1
gcc -std=c99 -O2 -Wall -Wextra -o cw1 cw1.c -lm
```

Notes:
- If you see `cw1.c: No such file or directory` make sure you `cd cw1` first (the source lives in the `cw1` subdirectory).
- The `-std=c99` flag ensures modern `for (int i = ...)` declarations compile cleanly.

## Run
From the same directory where the executable and matrix files are located:

```powershell
.\cw1
```

You should see progress messages like:
```
Training perceptron...
Completed epoch 20/100
...
Training complete!

Predictions for test set:
------------------------
Test image 0: not 1
Test image 1: 1
...
```

## File descriptions
- `cw1.c` — Main source file. Implements a small perceptron training/testing pipeline.
- `X.matrix` — Training images (binary matrix file).
- `Y.matrix` — Training labels (binary matrix file). Labels expected as numeric bytes, where 1 indicates digit `1` and other values indicate not `1`.
- `T.matrix` — Test images (binary matrix file).

## Matrix file format (how `read_matrix` interprets files)
The program's `read_matrix` function expects a simple binary layout:
1. Two `int` values written with `putw`/`getw` (or equivalent) for `numrow` then `numcol`.
2. Followed by `numrow * numcol` bytes (read via `getc`) containing pixel values (0–255).

If you need to produce your own `.matrix` files, write the two ints first (machine endianness applies) and then write single-byte pixel values.

## Implementation notes & limitations
- The program uses integer arithmetic (weights and pixel values are stored as `int`). It is intentionally minimal for coursework.
- `image2char` in `cw1.c` is currently a placeholder (TODO) — you can implement it if you want a textual visualization of images.
- The perceptron uses a bias term (augmented input vector with a leading `1`).

## Troubleshooting
- "No such file or directory" when compiling: `cd` into the `cw1` directory before running `gcc`.
- If compilation fails due to old compiler behavior, add `-std=c99` and ensure you use a recent GCC.
- If the program cannot open the `.matrix` files, verify they exist and you have read permission.

## Next steps / enhancements
- Implement `image2char` to visualize test/training images in the console.
- Add command-line options to specify alternative matrix file paths.
- Use `float`/`double` weights and a learning rate for more flexible training.
- Add a small unit-test harness that validates `read_matrix` with a generated file.

## License
MIT — feel free to reuse or modify.

---
Saved in this folder as `README.md`. If you'd like, I can also:
- Add sample `.matrix` generation code to create a small synthetic dataset.
- Add an example of the actual program output to `README.md` (from the run we did earlier).
