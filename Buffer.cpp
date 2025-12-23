#include "Buffer.h"
#include <iostream>

Buffer::Buffer() : podaci(nullptr), kapacitet(0), trenutnaVelicina(0) {}

Buffer::Buffer(int cap) : kapacitet(cap), trenutnaVelicina(0) {
    podaci = new Complex[kapacitet];
}

Buffer::Buffer(const Buffer& drugi)
    : kapacitet(drugi.kapacitet), trenutnaVelicina(drugi.trenutnaVelicina)
{
    if (kapacitet > 0) {
        podaci = new Complex[kapacitet];
        for (int i = 0; i < trenutnaVelicina; i++) {
            podaci[i] = drugi.podaci[i];
        }
    }
    else {
        podaci = nullptr;
    }
}

Buffer::~Buffer() {
    delete[] podaci;
}

void Buffer::push(const Complex& vrednost) {
    if (trenutnaVelicina < kapacitet) {
        podaci[trenutnaVelicina++] = vrednost;
        return;
    }
    // resize if full
    duplirajVelicinu();
    if (kapacitet == 0) { // ensure at least capacity 1
        kapacitet = 1;
        delete[] podaci;
        podaci = new Complex[kapacitet];
    }
    podaci[trenutnaVelicina++] = vrednost;
}

Complex Buffer::pop() {
    if (trenutnaVelicina > 0) {
        Complex zaBrisanje = podaci[--trenutnaVelicina];
        return zaBrisanje;
    }
    return Complex(); 
}

std::ostream& operator<<(std::ostream& ispis, const Buffer& buf) { 
    for (int i = 0; i < buf.trenutnaVelicina; i++) { 
        buf.podaci[i].stampaj(); 
        ispis << ", "; 
    }
    return ispis; 
}

void Buffer::duplirajVelicinu() {
    int noviKapacitet = (kapacitet == 0) ? 1 : kapacitet * 2;
    Complex* noviPodaci = new Complex[noviKapacitet];
    for (int i = 0; i < trenutnaVelicina; i++) {
        noviPodaci[i] = podaci[i];
    }
    delete[] podaci;
    podaci = noviPodaci;
    kapacitet = noviKapacitet;
}

void Buffer::skrati() {
    if (trenutnaVelicina == kapacitet) {
        return;
    }
    if (trenutnaVelicina == 0) {
        delete[] podaci;
        podaci = nullptr;
        kapacitet = 0;
        return;
    }
    Complex* skracen = new Complex[trenutnaVelicina];
    for (int i = 0; i < trenutnaVelicina; i++) {
        skracen[i] = podaci[i];
    }
    delete[] podaci;
    podaci = skracen;
    kapacitet = trenutnaVelicina;
}

int Buffer::getKapacitet() const {
    return kapacitet;
}

int Buffer::getTrenutnaVelicina() const {
    return trenutnaVelicina;
}

void Buffer::nadovezi(const Buffer& drugi) {
    while (kapacitet < trenutnaVelicina + drugi.trenutnaVelicina) {
        duplirajVelicinu();
    }
    for (int i = 0; i < drugi.trenutnaVelicina; i++) {
        podaci[trenutnaVelicina++] = drugi.podaci[i];
    }
}

void Buffer::izbaciSaLokacije(int lokacija) {
    if (lokacija < 0 || lokacija >= trenutnaVelicina) {
        return; 
    }
    for (int i = lokacija; i < trenutnaVelicina - 1; i++) {
        podaci[i] = podaci[i + 1];
    }
    trenutnaVelicina--;
}

void Buffer::izbaciManjeOd(const Complex& vrednost) {
    double modulGranica = vrednost.modul();
    int novaVelicina = 0;
    for (int i = 0; i < trenutnaVelicina; i++) {
        if (podaci[i].modul() >= modulGranica) {
            podaci[novaVelicina++] = podaci[i];
        }
    }
    trenutnaVelicina = novaVelicina;
}

double Buffer::prosecnaVrednost() const {
    if (trenutnaVelicina == 0) {
        return 0.0;
    }
    double suma = 0.0;
    for (int i = 0; i < trenutnaVelicina; i++) {
        suma += podaci[i].modul();
    }
    return suma / trenutnaVelicina;
}

Buffer& Buffer::operator=(const Buffer& drugi) {
    if (this == &drugi) {
        return *this;
    }
    delete[] podaci;

    kapacitet = drugi.kapacitet;
    trenutnaVelicina = drugi.trenutnaVelicina;

    if (kapacitet > 0) {
        podaci = new Complex[kapacitet];
        for (int i = 0; i < trenutnaVelicina; i++) {
            podaci[i] = drugi.podaci[i];
        }
    }
    else {
        podaci = nullptr;
    }

    return *this;
}

Buffer operator+(const Buffer& a, const Buffer& b) {
    int novaVel = a.trenutnaVelicina + b.trenutnaVelicina;
    Buffer result(novaVel);
    for (int i = 0; i < a.trenutnaVelicina; i++) {
        result.push(a.podaci[i]);
    }
    for (int i = 0; i < b.trenutnaVelicina; i++) {
        result.push(b.podaci[i]);
    }
    return result;
}


