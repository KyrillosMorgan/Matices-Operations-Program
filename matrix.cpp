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

  return Matrix(resultMat);
}
