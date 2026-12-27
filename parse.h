#include <iostream>
#include <string>
#include <vector>
#include "complex.h"
#include "matrix.h"
using namespace std;

inline Matrix parse(string input) {
    vector<vector<string>> M={{}};
    while (input.find("  ")!=string::npos) {
        input.erase(input.find("  ")+1,1);
    }
    int i=0;
    string e="";
    for (int n=0; n<input.length();n++) {
        char c=input[n];
        switch(c) {
            case '[':
                break;
            case ';': 
                i++;
                M.push_back({});
            case ' ':
            case ']':
                M[i-(c==';')].push_back(e);
                e="";
                break;
            default: 
                e+=c;
                break;
        }
    }
    return M;
}
inline void printM(Matrix m) {
    cout << '[';
    for (int i=0;i<m.getRows();i++){
        for (int j=0;j<m.getColumns();j++) {
            cout << m.getElement(i,j).toString();
            if (j!=m.getColumns()-1) cout << ' ';
        }
        if(i!=m.getRows()-1) cout << ';';
    }
    cout << ']';
}
