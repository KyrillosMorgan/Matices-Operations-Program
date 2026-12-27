#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include "matrix.h"
#include "parse.h"
using namespace std;
Matrix m={{
    {1,2+i,3},
    {4,5,6+5*i},
    {7,8,9}
}};
int main() {
    setprecision(2);
    printM(m);
}
