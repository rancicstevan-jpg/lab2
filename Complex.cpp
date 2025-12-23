#include "Complex.h"
#include <iostream>
#include <cmath>
using namespace std;

Complex::Complex() : re(0), im(0) {}

Complex::Complex(double r, double i) : re(r), im(i) {}

Complex::Complex(const Complex& c) : re(c.re), im(c.im) {}

double Complex::getRe() const {
    return re;
}

double Complex::getIm() const {
    return im;
}

void Complex::setRe(double r) {
    re = r;
}

void Complex::setIm(double i) {
    im = i;
}

void Complex::unos() {
    cout << "Unesite realni deo: ";
    cin >> re;
    cout << "Unesite imaginarni deo: ";
    cin >> im;
}

void Complex::stampaj() const { 
    if (im >= 0)
        cout << re << " + " << im << "i";
    else
        cout << re << " - " << -im << "i";
}

Complex Complex::saberiSa(const Complex& c) const { 
    return Complex(re + c.re, im + c.im); 
}

Complex Complex::oduzmi(const Complex& c) const { 
    return Complex(re - c.re, im - c.im); 
}

double Complex::modul() const {
    return sqrt(re * re + im * im); 
}

int Complex::uporediPoModulu(const Complex& c) const { 
    double mod1 = this->modul();
    double mod2 = c.modul();
    if (mod1 < mod2)
        return -1;
    else if (mod1 > mod2)
        return 1;
    else
        return 0;
}



