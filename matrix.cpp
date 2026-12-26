#include "matrix.h"

// Addition
Matrix Matrix::addMatrix(const Matrix& other) const {
  int r = getRows();
  int c = getColumns();

  if (r != other.getRows() || c != other.getColumns()) {
    throw std::invalid_argument("Matrix dimensions must be equal for addition.");
  }

  std::vector<std::vector<Complex>> resultMat(r, std::vector<Complex>(c));

  for (int i = 0; i < r; ++i) {
    for (int j = 0; j < c; ++j) {
      resultMat[i][j] = getElement(i, j) + other.getElement(i, j);
    }
  }

  return Matrix(resultMat);
}


// Subtraction
Matrix Matrix::subtractMatrix(const Matrix& other) const {
  int r = getRows();
  int c = getColumns();

  if (r != other.getRows() || c != other.getColumns()) {
    throw std::invalid_argument("Matrix dimensions must be equal for subtraction.");
  }

  std::vector<std::vector<Complex>> resultMat(r, std::vector<Complex>(c));

  for (int i = 0; i < r; ++i) {
    for (int j = 0; j < c; ++j) {
      resultMat[i][j] = getElement(i, j) - other.getElement(i, j);
    }
  }
  Matrix Matrix::transpose() const {
    int rows = getRows();
    int cols = getColumns();

    std::vector<std::vector<Complex>> result(
        cols, std::vector<Complex>(rows)
    );

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            result[j][i] = Mat[i][j];
        }
    }

    return Matrix(result);
}

  return Matrix(resultMat);
}
// Determinant
Complex Matrix::determinant() const {
    int n = getRows();

    if (n != getColumns()) {
        throw std::invalid_argument("Determinant requires a square matrix.");
    }

    if (n == 1) {
        return getElement(0, 0);
    }

    if (n == 2) {
        return getElement(0, 0) * getElement(1, 1)
             - getElement(0, 1) * getElement(1, 0);
    }

    Complex det = Complex::toComplex("0");

    for (int j = 0; j < n; j++) {
        std::vector<std::vector<Complex>> minor(n - 1,
            std::vector<Complex>(n - 1));

        for (int i = 1; i < n; i++) {
            int col = 0;

            for (int k = 0; k < n; k++) {
                if (k == j) {
                    continue;
                }

                minor[i - 1][col] = getElement(i, k);
                col++;
            }
        }

        Matrix minorMatrix(minor);

        Complex term = getElement(0, j) * minorMatrix.determinant();

        if (j % 2 == 0) {
            det = det + term;
        }
        else {
            det = det - term;
        }
    }

    return det;
}
