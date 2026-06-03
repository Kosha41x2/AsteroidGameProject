#ifndef PROYECTILE_H
#define PROYECTILE_H

#include "Asteroide.h"

enum class DamageType{
    NORMAL = 0, //Los asteroides tomarán uno de daño y se destruirán en caso de que tengan el mínimo número de vertices.
    FREEZING = 1,  //Los asteroides actuarán como los normales y además realentizarán los asteroides en un 50%
    EXPLOSIVE = 2 //Los ateroides se destruirán sin importar su número de vertices.
};

class Projectile{
private:
    static const int VERT_N = 4; //digamos que todos son cuadrados, el resto de constantes estarán en config por accesibilidad.

    Asteroide aster;
    DamageType dam_ty;

public:
    Projectile();
    Projectile(DamageType dm_tp);   //La forma del asteroide y velocidad siempre serán iguales. Si no hay parámetros se asumirá que es normal
    void mover();
    bool colision(const Asteroide & target) const;
    void impact(Asteroide & target) const;   //applies a type of damage to the target (Recibe un puntero, para luego poder eliminarlos).
    Asteroide * searchAsterColInteract(Asteroide * interactalbe, int util) const;
    void activate();
    void deactivate();
    void setDamageType(DamageType dm_tp);
    bool isActive() const;
    const Asteroide & getAster() const;
    DamageType getDamType() const;
    void setPosition(const Punto2D & pos);
};

#endif