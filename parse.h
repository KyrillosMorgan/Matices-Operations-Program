#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include "complex.h"
#include "matrix.h"
using namespace std;

string formatFloat(float f) {
    if(fabs(f-round(f)) < 1e-9) f=round(f);
    string s = to_string(f);
    size_t p = s.find('.');
    if (p != string::npos) {
        while (s.back() == '0') s.pop_back();
        if (s.back() == '.') s.pop_back();
    }
    return s;
}

string toString(Complex c) {
        string s = "";
        if (fabs(c.getReal()-0) > 1e-9) s += formatFloat(c.getReal());
        if ((c.getImag() > 0 && fabs(c.getReal()) > 1e-9)||(c.getImag() < 0 )) s += (c.getImag() > 0 ? "+" : "-");
        if (fabs(c.getImag()) > 1e-9) s += (fabs(c.getImag()-1)>1e-9?formatFloat(fabs(c.getImag())):"")+"i";
        if (s == "") s = "0";
        return s;
    }

int misspace(string s) {
    char dict[]={'[',']',';',' '};
        for (int n=0;n<s.size();n++) {
        for (char c:dict) {
            if (s[n]==c) {
                if ((n!=0 && s[n-1]==' ')) return n-1;
                else if ((n!=s.size()-1 && s[n+1]==' ')) return n+1;
            }
        }
        }
        return -1;
    }

inline Matrix parse(string input) {
    vector<vector<string>> M={{}};
    while (misspace(input)!=-1) {
        input.erase(misspace(input),1);
    }
    int i=0;
    string e="";
    for (char c:input) {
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
            cout << toString(m.getElement(i,j));
            if (j!=m.getColumns()-1) cout << ' ';
        }
        if(i!=m.getRows()-1) cout << ';';
    }
    cout << ']';
}
