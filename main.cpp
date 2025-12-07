#include "Buffer.h"
#include "Complex.h"
#include <iostream>
using namespace std;

int main() {
    Buffer buf1(5);
    buf1.push(Complex(1, 2));
    buf1.push(Complex(3, 4));
    buf1.push(Complex(5, 0));

    Buffer buf2(3);
    buf2.push(Complex(2, -1));
    buf2.push(Complex(0, 3));

    Buffer buf3(4);
    buf3.push(Complex(7, 14));
    buf3.push(Complex(1, 1));

    buf1.nadovezi(buf2);
    buf1.nadovezi(buf3);

    Buffer rezultat(10);
    rezultat = buf1;

    rezultat.izbaciSaLokacije(2);

    cout << rezultat << endl;

    return 0;
}