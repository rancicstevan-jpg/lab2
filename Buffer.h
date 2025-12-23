#pragma once
#include "Complex.h"
#include <iostream>
class Buffer
{
private:
    Complex* podaci;
    int kapacitet;
    int trenutnaVelicina;
public:
    Buffer();
    Buffer(int cap);
    Buffer(const Buffer& drugi);
    ~Buffer();
    void push(const Complex& vrednost);
    Complex pop();
    void duplirajVelicinu();
    void skrati();
    int getKapacitet() const;
    int getTrenutnaVelicina() const;
    void nadovezi(const Buffer& drugi);
    void izbaciSaLokacije(int lokacija);
    void izbaciManjeOd(const Complex& vrednost); //modul
    double prosecnaVrednost() const; //modul
    Buffer& operator=(const Buffer& drugi); 
    friend std::ostream& operator<<(std::ostream& ispis, const Buffer& buf); 
    friend Buffer operator+(const Buffer& a, const Buffer& b); 
};

