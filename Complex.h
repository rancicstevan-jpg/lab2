#pragma once
class Complex
{
private:
    double re;
    double im; 

public:
    Complex();
    Complex(double r, double i);
    Complex(const Complex& c);
    double getRe() const;
    double getIm() const;
    void setRe(double r);
    void setIm(double i);
    void unos();
    void stampaj() const;
    Complex saberiSa(const Complex& c) const; 
    Complex oduzmi(const Complex& c) const;
    double modul() const;
    int uporediPoModulu(const Complex& c) const;
};

