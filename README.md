# Matices Operations Program

A C++ console program for matrix arithmetic on complex numbers. The user types a matrix, then an operator, and the program prints the result. Matrices are written as text, parsed into a `Matrix` object whose cells are `Complex` numbers, and printed back in the same text form.

University project for the Computer Programming course. Deadline: Monday 28 December 2026.

## What the program does

One operation takes two or three lines of input: a matrix, an operator, and then either a second matrix or an exponent.

```
[1 2; 3 4]
+
[5 6; 7 8]
```

prints

```
[6 8;10 12]
```

The operator line is a single character:

| Line | Operation | Reads next | Result |
| --- | --- | --- | --- |
| `+` | addition | a second matrix of the same size | A + B |
| `-` | subtraction | a second matrix of the same size | A - B |
| `*` | multiplication | a second matrix, A's columns must equal B's rows | A times B |
| `/` | division | a second matrix, square and invertible | A times the inverse of B |
| `T` | transpose | nothing | A transposed |
| `D` | determinant | nothing, A must be square | one complex number |
| `I` | inverse | nothing, A must be square and invertible | A inverse |
| `^` | power | a line holding a whole number n >= 0 | A to the power n |

The operator line must be exactly one of those characters, with nothing before or after it. After printing a result the program prints a blank line and waits for the next matrix. It stops at the end of input.

A full session:

```
[1 2; 3 4]
D
[1+i 2; 3 4-2i]
T
[1 1; 0 1]
^
3
```

prints

```
-2

[1+i 3;2 4-2i]

[1 3;0 1]

```

## Build and run

There is no build system (no Makefile, no CMake). `main.cpp` is the only translation unit; every other file is a header.

```bash
g++ -std=c++17 main.cpp -o matices
./matices
```

It builds with no errors on g++ 11.4.

## Files

| File | Contents |
| --- | --- |
| `main.cpp` | `main()`: the read, dispatch and print loop |
| `complex.h` | `class Complex`: one complex number and its operators |
| `matrix.h` | `class Matrix`: storage, constructors, getters, and the declarations of the eight operations |
| `operations.h` | the bodies of all eight `Matrix` operations |
| `parse.h` | `parse`, `printM`, `toString`, `formatFloat`, `misspace` |
| `check.h` | `CheckInput`, currently a stub |
| `check input of matrix.cpp` | a standalone validator with its own `main()`; not compiled into the program |
| `tests/test.h` | helper that feeds `tests/input.txt` instead of the keyboard |
| `tests/input.txt` | one test case for each of the eight operators |
| `tests/Test Parsing.cpp` | small separate program that builds a `Matrix` in code and prints it |
| `.vscode/` | editor build settings, with Windows/MSYS2 paths |
| `.optional/` | unused experimental files, not included by anything |
| `main.exe` | a committed Windows build output, not used by the build command |

## Input format

A matrix is written between square brackets, rows separated by `;`, and elements inside a row separated by spaces:

```
[1 2; 3 4]
[1+i 2; 3 4-2i]
```

An element is a complex number written as `a+bi`, `a-bi`, `bi`, `i`, `-i`, or a plain real `a`. Spaces next to `[`, `]` and `;` are ignored, and repeated spaces between elements collapse to one separator. Tabs are not separators.

Every row must have the same number of elements. The program takes the column count from the first row.

Values with an absolute value at or below `1e-6` print as `0`, and a real number that is within `1e-6` of a whole number prints as that whole number.

## Work split

The split agreed in the project group on 25 December 2026 and completed on 28 December, with the commits GitHub attributes to each part.

| Member | Part | Commits |
| --- | --- | --- |
| Kyrillos Morgan | Parsing (`parse.h`), `main.cpp`, repository setup, `Complex` integration, division | 4fcaa12, 6f1a882, 4208df9, 7fca221, 1a54998, 0d52cda |
| David Morcos | Matrix class (`matrix.h`): storage, constructors, getters; inverse | 30771da, 3b7f3cf, 6d51b1d, 55cea35, 7093907, 0cd4c77, b005739, 9d29ce4, 3a4c92d, 6d8fbbd, d1668b9 |
| Armia Amir | Complex class (`complex.h`): the number type and its operators; matrix multiplication | 6f1a882, 7fca221 (committed by Kyrillos) |
| Mark Michel | Input validation (`check.h`, `check input of matrix.cpp`); power | eae2887, 1162d07 |
| Pauline Adel | Addition and subtraction, size-mismatch errors | 77f25d8 |
| Melania Milad | Determinant and transpose | 3a23905 (determinant); transpose committed by David (fa2572b) |

Two things worth knowing about that table. The commit column records what GitHub attributes, which is not always who wrote the code: parts were sent to whichever member was pushing at the time, so one member's commit can carry another member's work. Committing each file from its own author's account would make the history match the table exactly.

Transpose was moved to Melania and division was removed from Mark's scope in a group correction on 26 December; this table reflects that correction.

Matrix multiplication, inverse, division and power were unassigned until 28 December, when the leader split them in the group: multiplication to Armia, inverse to David, division to Kyrillos, power to Mark. This table includes that split.

## Dictionary

Every class, function and method in the code as it stands today, and where each body lives.

### `complex.h`: `class Complex`

One complex number, stored as two `float` values in the private members `real` and `imag`.

- `Complex(float r = 0, float i = 0)`: constructor, both parts default to 0.
- `friend Complex operator+(Complex a, Complex b)`: sum of two complex numbers.
- `friend Complex operator-(Complex a, Complex b)`: difference.
- `friend Complex operator*(Complex a, Complex b)`: product, `(ac - bd) + (ad + bc)i`.
- `friend Complex operator/(Complex a, Complex b)`: quotient, dividing by the squared magnitude of `b`. Throws `std::domain_error("MATH ERROR")` when `b` is zero.
- `float getReal()`: the real part.
- `float getImag()`: the imaginary part.
- `static Complex toComplex(string s)`: turns one element of text, such as `3+2i`, `i`, `-1-4i`, `+i` or `5`, into a `Complex`. Spaces inside the text are removed first.
- `static bool isNumber(string s, float &value)`: private helper. Reads the whole string with `strtof`, and reports false if anything is left over or the value is not finite.
- `static Complex syntaxError()`: private helper. Prints `Syntax error` and returns zero.
- `static Complex result(double r, double i)`: private helper used by every operator. Narrows the result to `float`, prints `Math error` and returns zero if the value is not finite.
- `const Complex i = Complex(0, 1)`: the constant `i`, defined at file scope after the class.

The four operators are friend functions defined inside the class, so they are used with ordinary operator syntax and are not called as members.

### `matrix.h`: `class Matrix`

- `std::vector<std::vector<Complex>> Mat`: the cells, row by row. Public.
- `Matrix(std::vector<std::vector<Complex>> v)`: builds the matrix from ready `Complex` values.
- `Matrix(std::vector<std::vector<std::string>> v)`: builds the matrix from rows of text, converting each cell with `Complex::toComplex`.
- `int getRows() const`: number of rows.
- `int getColumns() const`: number of columns, taken from the first row; 0 for an empty matrix.
- `Complex getElement(int r, int c) const`: the cell at row `r`, column `c`. No bounds check.
- Eight operations declared here, with their bodies in `operations.h`: `addMatrix`, `subtractMatrix`, `multiplyMatrix`, `transpose`, `determinant`, `inverse`, `divideMatrix`, `power`.

### `operations.h`

The bodies of the eight operations. It has no include guard; `main.cpp` includes it once, after `matrix.h`.

- `Matrix Matrix::addMatrix(const Matrix& other) const`: cell by cell sum. Throws `MATH ERROR` if the sizes differ.
- `Matrix Matrix::subtractMatrix(const Matrix& other) const`: cell by cell difference. Throws `MATH ERROR` if the sizes differ.
- `Matrix Matrix::multiplyMatrix(Matrix other) const`: the usual row by column product. Throws `MATH ERROR` if A's columns differ from B's rows.
- `Matrix Matrix::transpose() const`: rows become columns. Any size.
- `Complex Matrix::determinant() const`: Gaussian elimination with partial pivoting, choosing the pivot by largest magnitude. Returns `0` when the best pivot in a column is below `1e-12`. Throws `MATH ERROR` if the matrix is not square or is empty.
- `Matrix Matrix::inverse() const`: Gauss-Jordan elimination on an identity matrix, with row swaps. Throws `ERROR` if the matrix is not square or its determinant is near zero.
- `Matrix Matrix::divideMatrix(Matrix other) const`: returns `multiplyMatrix(other.inverse())`, so the divisor must be square and invertible.
- `Matrix Matrix::power(int n) const`: repeated multiplication, `n - 1` multiplications. Throws `MATH ERROR` if `n` is negative or the matrix is not square.

### `parse.h`

- `#define EPS 1e-6`: the tolerance used for printing.
- `string formatFloat(float f)`: rounds to the nearest whole number when the value is within `EPS` of it, converts with `to_string`, then strips trailing zeros and a trailing dot.
- `string toString(Complex c)`: the printed form of one cell. Prints `0` for zero, `i` and `-i` for the units, and `a+bi` or `a-bi` otherwise, without a coefficient of 1.
- `int misspace(string s)`: finds a space sitting next to `[`, `]` or `;` and returns its index, or `-1` if there is none.
- `Matrix parse(string input)`: removes those spaces, then splits the text into rows on `;` and cells on ` ` and `]`, and returns a `Matrix` built from the cell texts.
- `void printM(Matrix m)`: prints a matrix back as `[a b;c d]`.

`parse` and `printM` are `inline`, so including `parse.h` in more than one translation unit is safe.

### `check.h`

- `bool CheckInput(string s)`: returns `1` for every input. It is a stub, so `main` never reaches its syntax error path.

### `check input of matrix.cpp`

A separate program with its own `main()`. It is not compiled with `main.cpp`, and its function is named `checkInput`, while `main.cpp` calls `CheckInput`, so nothing in the project calls it.

- `bool isNumber(string s)`: reads the whole string as a float with `stringstream`.
- `bool isElement(string s)`: true for a real number, or for a complex number with a sign separating its two parts.
- `bool checkInput(string s)`: the matrix must start with `[` and end with `]`, be non-empty, and not end a row with `;`. Every element must pass `isElement`. Each row must hold between 1 and 100 elements, all rows must have the same length, and there must be at most 100 rows.

### `main.cpp`

- `int main()`: loops over standard input. It reads a matrix line, runs `CheckInput`, parses the matrix, reads the operator line, then reads a second matrix for `+ - * /` or an exponent for `^`. It prints the result, prints a blank line, and catches `std::exception`, printing `what()`. The loop ends at end of input.

## Error messages

The program prints these strings. They come from different places, which is why the wording is not consistent.

| Message | Printed when | Thrown by |
| --- | --- | --- |
| `MATH ERROR` | sizes do not match for `+ - *`, the matrix is not square for `D I ^`, the exponent is negative, a pivot vanishes, or a complex division is by zero | `operations.h`, `complex.h` |
| `ERROR` | the inverse or division target is not square, or its determinant is near zero | `Matrix::inverse` |
| `Syntax error` | one cell could not be read; the cell becomes 0 and the program carries on | `Complex::syntaxError` |
| `Math error` | a result overflowed `float`; the cell becomes 0 and the program carries on | `Complex::result` |
| `INVALID OPERATION` | the operator line is not one of the eight characters | `main` |
| `SYNTAX ERROR` | `CheckInput` returned false. Unreachable while `CheckInput` is a stub | `main` |
| `stoi` | the exponent line for `^` is not a number | `std::stoi`, uncaught |

## Tests

`tests/test.h` replaces `getline` with a reader that takes lines from `tests/input.txt` and echoes each one, then falls back to standard input when the file runs out. To use it, uncomment the two lines near the top of `main.cpp`:

```cpp
#include "tests/test.h"
#define INPUTPATH "tests/input.txt"
```

`tests/input.txt` holds one case for each operator. The output then reads like a session, with the input lines shown before each result.

`tests/Test Parsing.cpp` is unrelated to the harness: it builds a small matrix in code and prints it, to check parsing and printing on their own.
