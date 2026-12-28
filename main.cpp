#include <iostream>
#include <string>
#include <vector>
#include "complex.h"
#include "matrix.h"
#include "operations.h"
#include "parse.h"
#include "check.h"
#include <stdexcept>

using namespace std;
int main() {
    string input;
    while (getline(cin, input)) {
        try {
        if (CheckInput(input)) {
            Matrix m1=parse(input);
            cin.clear();
            getline(cin, input);
            string op[]={"+","-","*","/","T","D","I"};
            int o;
            for(o=0;o<7;o++) {
                if (input==op[o]) break;
            }
            if (o<4) {
                cin.clear();
                getline(cin, input);
                Matrix m2=parse(input);
                switch(o) {
                    case 0: printM(m1.addMatrix(m2)); break;
                    case 1: printM(m1.subtractMatrix(m2)); break;
                    case 2: printM(m1.multiplyMatrix(m2)); break;
                    //case 3: printM(m1.division(m2)); break;
                }
            }
            else {
                switch(o) {
                    case 4: printM(m1.transpose()); break;
                    case 5: cout << toString(m1.determinant()); break;
                    //case 6: printM(m1.inverse()); break;
                    case 7: cout << "INVALID OPERATION"; break;
                }
            }

        }
        else {
            cout << "SYNTAX ERROR";
        }
        cout << "\n\n";
        }
        catch (const std::exception& e) {
            cout << e.what();
            cout << "\n\n";
        }
    }
}