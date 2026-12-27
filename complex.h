#ifndef COMPLEX_H
#define COMPLEX_H

#include <iostream>
#include <string>
#include <cmath>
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

    friend Complex operator+(float a, const Complex& b) {
        return Complex(a + b.real, b.imag);
    }

    Complex operator-(Complex b) {
        return Complex(real - b.real, imag - b.imag);
    }

    Complex operator*(Complex b) {
        return Complex(real * b.real - imag * b.imag,
                       real * b.imag + imag * b.real);
    }

    friend Complex operator*(float a, const Complex& b) {
        return Complex(a * b.real, a * b.imag);
    }

    Complex operator/(Complex b) {
        Complex conj(b.real, -b.imag);
        Complex num = (*this) * conj;
        float denom = b.real * b.real + b.imag * b.imag;
        return Complex(num.real / denom, num.imag / denom);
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
};

Complex i(0, 1);
#endif