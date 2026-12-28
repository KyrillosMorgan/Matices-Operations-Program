#include "matrix.h"

// Addition
Matrix Matrix::addMatrix(const Matrix& other) const {
  int r = getRows();
  int c = getColumns();

  if (r != other.getRows() || c != other.getColumns()) {
   throw std::domain_error("MATH ERROR");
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
    throw std::domain_error("MATH ERROR");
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
        throw std::domain_error("MATH ERROR");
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
   Matrix Matrix::multiplyMatrix(Matrix other) const{
  int r1 = getRows();
  int c1 = getColumns();
  int r2 = other.getRows();
  int c2 = other.getColumns();


  if (c1 != r2) {
    throw std::domain_error("MATH ERROR");
  }

  std::vector<std::vector<Complex>> resultMat(r1, std::vector<Complex>(c2, Complex(0, 0)));

  for (int i = 0; i < r1; ++i) {
    for (int j = 0; j < c2; ++j) {
      Complex sum(0, 0);
      for (int k = 0; k < c1; ++k) {
        sum = sum+Mat[i][k]*other.Mat[k][j];
      }
      resultMat[i][j] = sum;
    }
  }

  return Matrix(resultMat);
}
Matrix Matrix::inverse() const
{
    int rows = getRows();
    int cols = getColumns();

    if(rows != cols)
        throw invalid_argument("ERROR");

    Complex det = determinant();

    if(det.getReal() * det.getReal() +
       det.getImag() * det.getImag() < 1e-12f)
        throw invalid_argument("ERROR");

    Matrix tempMat(Mat);

    std::vector<std::vector<Complex>> identity(
        rows, std::vector<Complex>(cols, Complex(0, 0))
    );

    // Create identity matrix
    for(int i = 0; i < rows; i++)
    {
        identity[i][i] = Complex(1, 0);
    }

    // Gauss-Jordan elimination
    for(int j = 0; j < cols; j++)
    {
        int pivotIndex = j;
        float maxValue = 0;

        // Find the best pivot
        for(int i = j; i < rows; i++)
        {
            float value =
                tempMat.Mat[i][j].getReal() * tempMat.Mat[i][j].getReal() +
                tempMat.Mat[i][j].getImag() * tempMat.Mat[i][j].getImag();

            if(value > maxValue)
            {
                maxValue = value;
                pivotIndex = i;
            }
        }

        if(maxValue < 1e-12f)
           throw std::domain_error("MATH ERROR");

        // Swap rows
        if(pivotIndex != j)
        {
            std::swap(tempMat.Mat[j], tempMat.Mat[pivotIndex]);
            std::swap(identity[j], identity[pivotIndex]);
        }

        // Normalize pivot row
        Complex pivot = tempMat.Mat[j][j];

        for(int k = 0; k < cols; k++)
        {
            tempMat.Mat[j][k] = tempMat.Mat[j][k] / pivot;
            identity[j][k] = identity[j][k] / pivot;
        }

        // Eliminate other rows
        for(int i = 0; i < rows; i++)
        {
            if(i == j)
                continue;

            Complex factor = tempMat.Mat[i][j];

            for(int k = 0; k < cols; k++)
            {
                tempMat.Mat[i][k] =
                    tempMat.Mat[i][k] - factor * tempMat.Mat[j][k];

                identity[i][k] =
                    identity[i][k] - factor * identity[j][k];
            }
        }
    }

    return Matrix(identity);
}
Matrix Matrix::divideMatrix(Matrix other) const{

//Ax B inverse
return multiplyMatrix(other.inverse());

}
Matrix Matrix:: power(int n) const{
Matrix result(Mat);
Matrix original(Mat);
int rows = getRows();
int cols = getColumns();

if (n < 0 || rows!= cols )
throw std::domain_error("MATH ERROR");
// the power is postive integer, and square Matrix
for(int i=0; i<n-1; i++){

    result = result.multiplyMatrix(original);
}
// matrix ^2 = matrix x matrix ,,, matrix^3 = matrix x matrix x matrix ....
 return Matrix(result);   
}
  
