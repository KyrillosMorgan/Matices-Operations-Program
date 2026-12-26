#pragma once

#include <string>
#include <vector>
#include "complex.h"
#include <stdexcept>

class Matrix {
public:
    std::vector<std::vector<Complex>> Mat;

    // empty 2d vector to store Matrix in it
    Matrix(std::vector<std::vector<std::string>> v) {
        Mat.resize(v.size());

        // converting the same number of rows in string to the matrix to have the same number of rows also
        for (std::size_t x = 0; x < v.size(); x++) {
            Mat[x].resize(v[x].size());
        }

        //toComolex a required function from the Complex class
        for (std::size_t i = 0; i < v.size(); i++) {
            for (std::size_t j = 0; j < v[i].size(); j++) {
                Mat[i][j] = Complex::toComplex(v[i][j]);
            }
        }
    }
    Matrix(std::vector<std::vector<Complex>> v) {
    Mat = v;
    }

    int getRows const() {
        return Mat.size();
    }

    int getColumns const() {
        if (Mat.empty()) {
            return 0;
        }
        return Mat[0].size();
    }

    Complex getElement const (int r, int c) {
        // if i want to call any element in the matrix just call the matrix beside it each position represented by row and coloumn
        return Mat[r][c];
    }

    //code for Mat A + Mat B
    Matrix addMatrix(Matrix);
    //code for Mat A - Mat B
    Matrix subtractMatrix(Matrix);
    //code for Mat A * Mat B
    Matrix multiplyMatrix(Matrix);
    //code for transpose operation
    Matrix transpose()
{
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
    Complex determinant();
    //code for inverseComplex determinant()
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
            det = det.multiply(Complex(-1, 0));
        }

        Complex diagonal = temp[i][i];

        det = det.multiply(diagonal);

        for (int j = i + 1; j < rows; j++)
        {
            Complex factor =
                temp[j][i].divide(diagonal);

            for (int k = i + 1; k < cols; k++)
            {
                temp[j][k] = temp[j][k].subtract(
                    factor.multiply(temp[i][k])
                );
            }

            temp[j][i] = Complex(0, 0);
        }
    }

    return det;
}
    Matrix inverse();
    // code for division
    Matrix division(Matrix);
};
