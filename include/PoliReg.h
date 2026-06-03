#ifndef POLIREG_H
#define POLIREG_H

#include "Punto2D.h"
#include "iostream"
#include <cmath>
#include <string>

class PoliReg{
private:
    static const int MAX_VERT;
    static const int MIN_VERT;
    static const float MAX_RADIO;
    static const float MIN_RADIO;

    Punto2D *vertices;
    int N;
    Punto2D centro;
    float radio;

    void deleteMem();
    void reserveMem();
    void calculateVert();
    void copy(const PoliReg & other);
    void changeVertN(int delta);
public:
    PoliReg();
    PoliReg(int n_vert, const Punto2D & center, float rad);
    PoliReg(const PoliReg & other);

    PoliReg& operator=(const PoliReg & other);
    friend std::ostream& operator<< (std::ostream & out, const PoliReg & p);
    friend std::istream& operator>> (std::istream & in, PoliReg & p);
    bool operator==(const PoliReg & other) const;
    bool operator<(const PoliReg & other) const;


    void agregaVertice();
    void eliminaVertice();
    void expande(float delta);
    void contrae(float delta);
    bool colision(const PoliReg & other) const;
    void mover(float dx, float dy);
    void rotar(float rad);
    std::string toString() const;
    float perimetro() const;
    int getLados() const;
    float getRadio() const;
    const Punto2D & getVertice(int index) const;
    const Punto2D & getCentro() const;
    ~PoliReg();
};

#endif