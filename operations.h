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

// Determinant
Complex Matrix::determinant() const
    //code for Complex determinant()
{
    int rows = getRows();
    int cols = getColumns();

    if (rows != cols || rows == 0)
    {
        throw invalid_argument("ERROR");
    }

    vector<vector<Complex>> temp = Mat;

    Complex det(1, 0);

    for (int i = 0; i < rows; i++)
    {
        int pivot = i;
        float maxValue = 0;

        for (int j = i; j < rows; j++)
        {
            float r = temp[j][i].getReal();
            float im = temp[j][i].getImag();
            float value = r * r + im * im;

            if (value > maxValue)
            {
                maxValue = value;
                pivot = j;
            }
        }

        if (maxValue < 1e-12f)
        {
            return Complex(0, 0);
        }

        if (pivot != i)
        {
            swap(temp[i], temp[pivot]);
            det = det*Complex(-1, 0);
        }

        Complex diagonal = temp[i][i];

        det = det*diagonal;

        for (int j = i + 1; j < rows; j++)
        {
            Complex factor =
                temp[j][i]/diagonal;

            for (int k = i + 1; k < cols; k++)
            {
                temp[j][k] = temp[j][k]-
                    factor*temp[i][k];
            }

            temp[j][i] = Complex(0, 0);
        }
    }

    return det;
}
    //Matrix multiplyMatrix(Matrix) const;
    //Matrix inverse() const;
    //Matrix division(Matrix) const;
    //Matrix power(int n) const;
  
