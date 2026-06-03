#ifndef CONFIG_H
#define CONFIG_H

#include <cmath>
#include "Punto2D.h"

const int MAX_X = 1920;
const int MAX_Y = 1080;
const char TITTLE [] = "Asteroid Game";


const int FLOAT_PRESITION = 1000000;
const float MAX_VEL = 1;
const float MAX_GIRO = M_PI * 0.0003;
const int MAX_VERT = 12;
const int MIN_VERT = 3;

const int MAX_ASTER = 16;

constexpr float MAX_RANDOM_SIZE = 95;
const float MIN_RANDOM_SIZE = 10;
const float MAX_RANDOM_VEL = 0.1;   //El juego cogerá valores random para los asteroides basandose en esto
const float MIN_RANDOM_VEL = 0.01;
const float MAX_RANDOM_GIRO = MAX_GIRO;
const float MIN_RANDOM_GIRO = -MAX_GIRO;



const float PROJECT_SPEED = 0.15;
const int PROJECT_SIZE = 3;
const float FREEZING_FACTOR = 0.5;


const int NORMAL_PROJ_COOLDOWN = 800; //La cantidad de ticks que tienen que pasar que que puedas disparar otro disparo.
const int FREEZ_PROJ_COOLD = NORMAL_PROJ_COOLDOWN * 2;  //De normal al ser un disparo más poderoso debería tener dos veces más tiempo de espera
const int EXPLO_PROJ_COOLD = NORMAL_PROJ_COOLDOWN * 10; //al ser un disparo muy poderoso tardará 10 veces más en recargarse.
const int MAX_PROJECTILES = MAX_Y * 2/(PROJECT_SPEED*NORMAL_PROJ_COOLDOWN);    //La cantidad máxima de projectiles que caben en la pantalla será la altura de la pantalla entre la separación de distancia mínima entre proyectiles.


const float INITIAL_SHIP_X = MAX_X/2;
constexpr float INITIAL_SHIP_Y = MAX_Y*4/5;
const float SHIP_SIZE = 20;
const float SHIP_SPEED = 0.1;
const int SHIP_LIVES = 3;

const Punto2D UP(0, -SHIP_SPEED);
const Punto2D DOWN(0, SHIP_SPEED);
const Punto2D LEFT(-SHIP_SPEED, 0);
const Punto2D RIGHT(SHIP_SPEED, 0);

#endif