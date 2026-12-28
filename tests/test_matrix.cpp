#include <iostream>
#include <string>
#include <vector>
#include "complex.h"
#include "matrix.h"
#include "parse.h"
using namespace std;
int main() {

    // Test 1: Constructor using strings
    Matrix A({
        {"1+2i", "3+4i"},
        {"5+6i", "7+8i"}
    });

    cout << "Matrix A:" << endl;
    cout << "Rows: " << A.getRows() << endl;
    cout << "Columns: " << A.getColumns() << endl;

    cout << "Element [0][0]: " << A.getElement(0, 0) << endl;
    cout << "Element [0][1]: " << A.getElement(0, 1) << endl;
    cout << "Element [1][0]: " << A.getElement(1, 0) << endl;
    cout << "Element [1][1]: " << A.getElement(1, 1) << endl;



    // Test 2: Constructor using Complex vector
    vector<vector<Complex>> v = {
        {Complex(1, 2), Complex(3, 4) , Complex(5,6)},
        {Complex(7, 8), Complex(9, 10), Complex(11,12)}
    };

    Matrix B(v);

    cout << "\nMatrix B:" << endl;
    cout << "Rows: " << B.getRows() << endl;
    cout << "Columns: " << B.getColumns() << endl;

    cout << "Element [0][0]: " << B.getElement(0, 0) << endl;
    cout << "Element [0][1]: " << B.getElement(0, 1) << endl;
    cout << "Element [0][2]: " << B.getElement(0, 2) << endl;
    cout << "Element [1][0]: " << B.getElement(1, 0) << endl;
    cout << "Element [1][1]: " << B.getElement(1, 1) << endl;
    cout << "Element [1][2]: " << B.getElement(1, 2) << endl;

    return 0;
}
