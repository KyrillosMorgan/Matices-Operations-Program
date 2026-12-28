#include <iostream>
#include <string>
#include <vector>
#include "complex.h"
#include "../matrix.h"
#include "../operations.h"
#include "../parse.h"
using namespace std;
int main() {
// Testing Matrix class
    // Test 1: Constructor using strings  //2d vector
vector<vector<string>> s = {
    {"1+2i", "3+4i"},
    {"5+6i", "7+8i"}
};

Matrix A(s);

cout << "Matrix A:" << endl;
cout << "Rows: " << A.getRows() << endl;
cout << "Columns: " << A.getColumns() << endl;

    cout << "Element [0][0]: " << toString(A.getElement(0, 0)) << endl;
    cout << "Element [0][1]: " << toString(A.getElement(0, 1)) << endl; 
    cout << "Element [1][0]: " << toString(A.getElement(1, 0)) << endl;
    cout << "Element [1][1]: " << toString(A.getElement(1, 1)) << endl;    



    // Test 2: Constructor using Complex vector
    vector<vector<Complex>> v = {
        {Complex(1, 2), Complex(3, 4) , Complex(5,6)},
        {Complex(7, 8), Complex(9, 10), Complex(11,12)}
    };

    Matrix B(v);

    cout << "\nMatrix B:" << endl;
    cout << "Rows: " << B.getRows() << endl;
    cout << "Columns: " << B.getColumns() << endl;

    cout << "Element [0][0]: " << toString(B.getElement(0, 0)) << endl;
    cout << "Element [0][1]: " << toString(B.getElement(0, 1)) << endl;
    cout << "Element [0][2]: " << toString(B.getElement(0, 2)) << endl;
    cout << "Element [1][0]: " << toString(B.getElement(1, 0)) << endl;
    cout << "Element [1][1]: " << toString(B.getElement(1, 1)) << endl;
    cout << "Element [1][2]: " << toString(B.getElement(1, 2)) << endl;
   

// Testing Inverse operation


    // // Test 1: Real 2x2 Matrix
    // cout << "Test 1: Real 2x2 Matrix" << endl;
    // Matrix A = parse("[1 2;3 4]");
    // printM(A.inverse());
    // cout << endl << endl;


    // // Test 2: Complex 3x3 Matrix
    // cout << "Test 2: Complex 3x3 Matrix" << endl;
    // Matrix B = parse("[1 i 0;0 1 i;0 0 1]");
    // printM(B.inverse());
    // cout << endl << endl;


    // // Test 3: Singular Complex Matrix
    // cout << "Test 3: Singular Complex Matrix" << endl;
    // try {
    //     Matrix C = parse("[1+i 2i;2+2i 4i]");
    //     printM(C.inverse());
    // }
    // catch (const domain_error& e) {
    //     cout << e.what();
    // }
    // cout << endl << endl;


    // // Test 4: Non-square Complex Matrix
    // cout << "Test 4: Non-square Complex Matrix" << endl;
    // try {
    //     Matrix D = parse("[1+i 2i 3;4 5-i 6i]");
    //     printM(D.inverse());
    // }
    // catch (const invalid_argument& e) {
    //     cout << e.what();
    // }
    // cout << endl;
 return 0;
}


