#include "Punto2D.h"
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>



using namespace std;

// constructor sin parametros.

Punto2D::Punto2D() {
    x = rand() % MIN_DIM - MIN_DIM/2;
    y = rand() % MIN_DIM - MIN_DIM/2;
}

// distancia entre dos puntos
float Punto2D::distancia(const Punto2D & otro) const {
    float xx = otro.x - this->x;
    float yy = otro.y - this->y;

    return (sqrt(xx * xx + yy * yy));
}

bool Punto2D::colision(const Punto2D & otro) const {
    float d = this->distancia(otro);
    return (d <= UMBRAL);
}

float Punto2D::getX() const {
    return (x);
}

float Punto2D::getY() const {
    return (y);
}


void Punto2D::setXY(float _x, float _y){
    x = _x;
    y = _y;
}


void Punto2D::mover(float dx, float dy) {
    x += dx;
    y += dy;
}

// rota el punto alrededor de otro punto (posX, posY) cierta cantidad de rads (radianes)
void Punto2D::rotar(const Punto2D & pivot, float rads) {
    float deltaX = x - pivot.getX();
    float deltaY = y - pivot.getY();

    x = pivot.getX() + deltaX * cos(rads) - deltaY * sin(rads);
    y = pivot.getY() + deltaX * sin(rads) + deltaY * cos(rads);

}  

std::string Punto2D::toString() const{
    string s = "";
    s = "(x: " + to_string(x) + ", y: " + to_string(y) + ")";
    
    return s;
}

// mueve el punto en dirección a otro. 
// se utiliza un factor que simula la velocidad
void Punto2D::moverHacia(const Punto2D & destino, float speed){
//calculo del desplazamiento
float dx= getX()- destino.getX();
float dy= getY()- destino.getY();
float modulo = sqrt(dx*dx+dy*dy);
//recuerdas vectores unitarios?
dx=-dx/modulo;
dy=-dy/modulo;

x += speed*dx;
y += speed*dy;
}

std::ostream& operator<<(std::ostream & out, const Punto2D & p){
    out << p.toString();
    return out;
}

std::istream& operator>>(std::istream & in, Punto2D & p){
    char c_format;
    in >> c_format >> p.x >> c_format >> p.y >> c_format;
    return in;
}

bool Punto2D::operator==(const Punto2D& other) const{
    bool is_x_eq = fabs(other.x - x) < EQ_THRESH;
    bool is_y_eq = fabs(other.y - y) < EQ_THRESH;
    return is_x_eq && is_y_eq;
}

float Punto2D::module() const{
    return distancia(Punto2D(0, 0));
}

Punto2D Punto2D::normalized() const{
    Punto2D norm = *this;
    norm.normalize();
    return norm;
}

Punto2D & Punto2D::normalize() {
    x /= module();
    y /= module();
    return *this;
}

Punto2D & Punto2D::scale(float factor){
    x *= factor;
    y *= factor;
    return *this;
}