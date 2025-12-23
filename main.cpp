#include "Buffer.h"
#include "Complex.h"
#include <iostream>
#include <fstream>
using namespace std;

int main() {
    ifstream file("ulaznipodaci.txt");

    int kap1, kap2, kap3;
    file >> kap1 >> kap2 >> kap3;

    Buffer buf1(kap1);
    double re, im;
    file >> re >> im; buf1.push(Complex(re, im));
    file >> re >> im; buf1.push(Complex(re, im));
    file >> re >> im; buf1.push(Complex(re, im));

    Buffer buf2(kap2);
    file >> re >> im; buf2.push(Complex(re, im));
    file >> re >> im; buf2.push(Complex(re, im));

    Buffer buf3(kap3);
    file >> re >> im; buf3.push(Complex(re, im));
    file >> re >> im; buf3.push(Complex(re, im));

    file.close();

    buf1.nadovezi(buf2);
    buf1.nadovezi(buf3);

    Buffer rezultat(10);
    rezultat = buf1;

	Buffer rezultatAliSaPlus = buf1 + buf2 + buf3;

    rezultat.izbaciSaLokacije(2);

    cout << rezultat << endl;

	cout << rezultatAliSaPlus << endl;

    return 0;
}