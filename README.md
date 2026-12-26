# Matices Operations Program

A C++ console program for matrix operations on complex numbers. The user types a matrix as text, the program parses it into a `Matrix` object whose cells are `Complex` numbers, and prints it back. The matrix operations are being added piece by piece by the team; `main.cpp` today only reads, parses and prints a matrix.

University project for the Computer Programming course. Deadline: Monday 28 December 2026.

## Files

| File | What it holds |
| --- | --- |
| `complex.h` | `class Complex`: one complex number and its operators |
| `matrix.h` | `class Matrix`: storage, constructors, getters, transpose, and the declarations of the operations |
| `check.h` | `CheckInput`: checks that the typed input can be used |
| `parse.h` | `parse`: turns the typed text into a `Matrix`; `printM`: prints a `Matrix` |
| `main.cpp` | `main`: the read, check, parse and print loop |

## Build and run

There is no build system (no Makefile or CMake), so compile `main.cpp` directly; every other file is a header.

```bash
g++ -std=c++17 main.cpp -o matices
./matices
```

The program reads from standard input and writes to standard output.

**Current build state:** the project does not compile as it stands. `parse.h` line 38 calls `Complex::toString()`, which `complex.h` does not define yet. That is the only compile error; everything else compiles.

## Input format

A matrix is written between square brackets, rows separated by `;`, and elements separated by spaces:

```
[1 2; 3 4]
[1+i 2; 3 4-2i]
```

An element is a complex number written as `a+bi`, `a-bi`, `bi`, `i`, `-i`, or a plain real `a`.

Two limits in the current code: `main.cpp` reads with `cin >> input`, which stops at the first space, so a matrix containing spaces is cut at the first one; and the `while (true)` loop has no exit, so the program runs until it is stopped.

## Team split

The split agreed in the project group on 25 December 2026:

| Member | Part |
| --- | --- |
| Kyrillos Morgan | Parsing (`parse.h`), `main.cpp`, repository setup |
| David Morcos | Matrix class (`matrix.h`): storage, constructors, getters, transpose |
| Armia Amir | Complex class (`complex.h`): the number type and its operators |
| Mark Michel | Input check (`check.h`), and Complex division |
| Pauline Adel | Matrix addition and subtraction |
| Melania Milad | Determinant and transpose |

Not assigned yet: matrix multiplication, division and inverse.

## Dictionary

Every class, function and method in the code as it stands today.

### `complex.h`

**`class Complex`**: one complex number, stored as two floats, `real` and `imag`.

- `Complex(float r = 0, float i = 0)`: constructor; both parts default to 0.
- `Complex operator+(Complex b)`: returns the sum of two complex numbers.
- `Complex operator-(Complex b)`: returns the difference of two complex numbers.
- `Complex operator*(Complex b)`: returns the product, `(ac-bd) + (ad+bc)i`.
- `float getReal()`: returns the real part.
- `float getImag()`: returns the imaginary part.
- `static Complex toComplex(string s)`: turns text such as `3+2i`, `i`, `-1-4i` or `5` into a `Complex`.

Not written yet: `operator/` (division), `toString()` (needed by `printM`), `conjugate()`.

### `check.h`

- `bool CheckInput(string s)`: checks that the typed input can be used. It is a stub that returns 1 for every input, so the `ERROR` path in `main.cpp` is never taken.

### `matrix.h`

**`class Matrix`**: the matrix itself, stored in the public member `Mat` as `vector<vector<Complex>>`.

- `Matrix(vector<vector<string>> v)`: builds the matrix from rows of text elements, converting each cell with `Complex::toComplex`.
- `Matrix(vector<vector<Complex>> v)`: builds the matrix from ready `Complex` values.
- `int getRows()`: number of rows.
- `int getColumns()`: number of columns, taken from the first row.
- `Complex getElement(int r, int c)`: the element at row `r`, column `c`.
- `Matrix transpose()`: returns the transposed matrix. Implemented.
- `Matrix addMatrix(Matrix)`: declared only, no body yet.
- `Matrix subtractMatrix(Matrix)`: declared only, no body yet.
- `Matrix multiplyMatrix(Matrix)`: declared only, no body yet.
- `Complex determinant()`: declared only, no body yet.
- `Matrix inverse()`: declared only, no body yet.
- `Matrix division(Matrix)`: declared only, no body yet.

### `parse.h`

- `Matrix parse(string input)`: removes repeated spaces and splits the text into rows (on `;`) and elements (on ` ` and `]`), then returns a `Matrix`.
- `void printM(Matrix m)`: prints the matrix back in the same `[...; ...]` form. It calls `Complex::toString()`, which does not exist yet.

### `main.cpp`

- `int main()`: loops forever: reads one token from standard input, runs `CheckInput` on it, then either parses and prints the matrix or prints `ERROR`.

## What is still missing

- `Complex::toString()`, which is why the build fails.
- `Complex::operator/` and `Complex::conjugate()`.
- A real body for `CheckInput`.
- `Matrix::addMatrix`, `subtractMatrix`, `multiplyMatrix`, `determinant`, `inverse` and `division`.
