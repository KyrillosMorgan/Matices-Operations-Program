#pragma once

#include <string>
#include <vector>
#include "complex.h"
#include <stdexcept>

class Matrix {
public:
    std::vector<std::vector<Complex>> Mat;
     Matrix(std::vector<std::vector<Complex>> v) {
    Mat = v;
    }

    // empty 2d vector to store Matrix in it
    Matrix(std::vector<std::vector<std::string>> v) {
        Mat.resize(v.size());
         // Constructors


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

    int getRows ()const {
        return Mat.size();
    }

    int getColumns ()const {
        if (Mat.empty()) {
            return 0;
        }
        return Mat[0].size();
    }

    Complex getElement (int r, int c) const {
        // if i want to call any element in the matrix just call the matrix beside it each position represented by row and coloumn
        return Mat[r][c];
    }
    Matrix addMatrix(const Matrix& other) const;
    Matrix subtractMatrix(const Matrix& other) const;
    Matrix multiplyMatrix(Matrix) const;
    Matrix transpose() const;
    Complex determinant() const;
    Matrix inverse() const;
    Matrix divideMatrix(Matrix) const;
    Matrix power(int n) const;
};
