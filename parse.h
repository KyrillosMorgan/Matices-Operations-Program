#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <sstream>
#include <iomanip>
#include "complex.h"
#include "matrix.h"
#ifdef hasImaginary
#undef hasImaginary
#endif
using namespace std;

#define EPS 1e-5

string formatFloat(float f) {
    if(f<1e6) f=round(f/EPS)*EPS;
    ostringstream ss;
    ss << fixed << setprecision(5) << f;
    string s = ss.str();
    size_t p = s.find('.');
    if (p != string::npos) {
        while (s.back() == '0') s.pop_back();
        if (s.back() == '.') s.pop_back();
    }
    return s;
}

string toString(Complex c) {
        string s = "";
        bool R=fabs(c.getReal()) > EPS;
        bool hasImaginary =fabs(c.getImag()) > EPS;
        if (R) s += formatFloat(c.getReal());
        if ((hasImaginary && R)||(c.getImag() < -EPS)) s += (c.getImag() > 0 ? "+" : "-");
        if (hasImaginary) s += (fabs(fabs(c.getImag())-1)>EPS ? formatFloat(fabs(c.getImag())) : "") +"i";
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
    cout<<'[';
    for (int i=0;i<m.getRows();i++){
        for (int j=0;j<m.getColumns();j++) {
            cout << toString(m.getElement(i,j));
            if (j!=m.getColumns()-1) cout << ' ';
        }
        if(i!=m.getRows()-1) cout<<';';
    }
    cout<<']';
}
