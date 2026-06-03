#ifndef ASTEROIDE_H
#define ASTEROIDE_H

#include "PoliReg.h"
#include "Config.h"

enum class Dimentions{
    HORIZONTAL = 0,
    VERTICAL = 1
};

class Asteroide{
private:
    PoliReg roca;
    Punto2D veloc;
    float giro;
    bool activated;

    /*
        Para que dos asteroides no repitan el mismo punto de aparición necesitamos una matriz estática que sepa en
        qué puntos a aparecido ya un asteroides, no es la solución más elegante, pero si queremos que el contructor
        pueda inicializar el asteroide de forma random es lo que tenemos que hacer.
    */

    static const int GRID_COLS = MAX_X/(MAX_RANDOM_SIZE*2);
    static const int GRID_ROWS = INITIAL_SHIP_Y/((MAX_RANDOM_SIZE - 1)*2);  //Hacemos que los asteroides solo puedan aparecer delante de la nava, pero no detrás
    static bool spawn_grid[GRID_ROWS][GRID_COLS];

    bool topSpeedLim(); //Controla el limite de velocidad, y lo pone con el módulo máximo maximo con la misma direccion.
    bool topRadLim();   //topa el giro al máximo y -máximo (giro máximo a la izquierda y derecha).
    void recieveHit();
public:
    Asteroide();
    Asteroide(const PoliReg & pol, const Punto2D & vel, float rads);
    void randomize();
    void mover();
    void rotar();
    bool colision(const Asteroide & other) const;
    bool isOutOfLim(Dimentions axis, int lower_lim, int upper_lim) const;
    void setVelocidad(const Punto2D & new_vel);
    void swapSpeeds(Asteroide & other);
    void bounceWithLimit(Dimentions axis);
    Asteroide * searchAsterCol(Asteroide * interatable, int util) const; //Devuelve un puntero al asteroide con el que colisiona.
    void scaleSpeed(float factor);
    void damageElseDestroy();
    void deactivate();
    void activate();
    bool isActive() const;
    void setRad(float rad);
    void setPosition(Punto2D pos);  //Este método es necesario para que los proyectiles se puedan teleportar al jugador
    float getRad() const;
    const Punto2D & getVel() const;
    const PoliReg & getRoc() const;
};

int genRandomN(int min, int max);
float genRandomF(float min, float max);

#endif