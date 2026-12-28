
#ifndef COMPLEX_H
#define COMPLEX_H

#include <iostream>
#include <string>
#include <cstdlib>
#include <cmath>
#include <cctype>
#include <stdexcept>
using namespace std;

class Complex {

private:
    double real, imag;

    // true if the whole string is a valid number
    static bool isNumber(string s, double &value) {
        char *end;
        value = strtod(s.c_str(), &end);
        return !s.empty() && *end == '\0' && isfinite(value);
    }

    static Complex syntaxError() {
        cout << "Syntax error" << endl;
        return Complex();
    }

    // builds the result, or reports a number that is too big
    static Complex result(double r, double i) {
        if (!isfinite(r) || !isfinite(i)) {
            cout << "Math error" << endl;
            return Complex();
        }
        return Complex(r, i);
    }

public:

    Complex(double r = 0, double i = 0) {
        real = r;
        imag = i;
    }

    friend Complex operator+(Complex a, Complex b) {
        return result(a.real + b.real, a.imag + b.imag);
    }

    friend Complex operator-(Complex a, Complex b) {
        return result(a.real - b.real, a.imag - b.imag);
    }

    friend Complex operator*(Complex a, Complex b) {
        double x = a.real, y = a.imag, u = b.real, v = b.imag;
        return result(x * u - y * v, x * v + y * u);
    }

    friend Complex operator/(Complex a, Complex b) {
        double x = a.real, y = a.imag, u = b.real, v = b.imag;
        double d = u * u + v * v;

        if (d == 0) {
            throw std::domain_error("MATH ERROR");
        }

        return result((x * u + y * v) / d, (y * u - x * v) / d);
    }

    double getReal() const { return real; }
    double getImag() const { return imag; }

    static Complex toComplex(string input) {

        string s;
        for (char c : input)
            if (!isspace((unsigned char)c)) s += c;   // remove spaces

        double r = 0, i = 0;

        if (s.empty())
            return syntaxError();

        if (s.back() != 'i') {                        // real only
            if (!isNumber(s, r)) return syntaxError();
            return Complex(r, 0);
        }

        s.pop_back();                                 // remove 'i'

        // p = where the first number ends
        char *end;
        strtod(s.c_str(), &end);
        size_t p = end - s.c_str();

        if (p > 0 && p < s.size()) {                  // there are two parts
            if (!isNumber(s.substr(0, p), r) || (s[p] != '+' && s[p] != '-'))
                return syntaxError();
            s = s.substr(p);                          // keep imaginary part
        }

        if (s == "" || s == "+") i = 1;
        else if (s == "-") i = -1;
        else if (!isNumber(s, i)) return syntaxError();

        return Complex(r, i);
    }
};

const Complex i = Complex(0, 1);

#endif
