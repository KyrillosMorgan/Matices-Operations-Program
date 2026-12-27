#include <iostream>
#include <string>
#include <vector>
#include "complex.h"
#include "matrix.h"
#include "operations.h"
#include "parse.h"
#include "check.h"

using namespace std;
int main() {
    while (true) {
        string input;
        cin >> input;
        if (CheckInput(input)) {
            Matrix m1=parse(input);
            printM(m1);
        }
        else cout << "ERROR";

    }
}