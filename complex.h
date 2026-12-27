#ifndef COMPLEX_H
#define COMPLEX_H

#include <iostream>
#include <string>
using namespace std;

class Complex {

private:
    float real, imag;

public:

    Complex(float r = 0, float i = 0) {
        real = r;
        imag = i;
    }

    Complex operator+(Complex b) {
        return Complex(real + b.real, imag + b.imag);
    }

    Complex operator-(Complex b) {
        return Complex(real - b.real, imag - b.imag);
    }

    Complex operator*(Complex b) {
        return Complex(real * b.real - imag * b.imag,
                       real * b.imag + imag * b.real);
    }

    float getReal() { return real; }
    float getImag() { return imag; }

    static Complex toComplex(string s) {
        float r = 0, i = 0;

        if (s.back() != 'i')
            r = stof(s);
        else {
            s.pop_back();

            if (s == "" || s == "+") i = 1;
            else if (s == "-") i = -1;
            else {
                size_t p = s.find_first_of("+-", 1);

                if (p == string::npos)
                    i = stof(s);
                else {
                    r = stof(s.substr(0, p));
                    i = stof(s.substr(p));
                }
            }
        }

        return Complex(r, i);
    }
    static Complex toString(Complex c) {
        string s = to_string(c.real);
        if (c.imag >= 0) s += "+";
        s += to_string(c.imag) + "i";
        return Complex(c.real, c.imag);
    }
};

#endif