#ifndef GAME_INTERACTIONS_H
#define GAME_INTERACTIONS_H

#include "Projectile.h"
#include <cassert>

void controlAstersBoundries(Asteroide * asters, int util);

void controlProjsBoundries(Projectile * projs, int & util);

/*
    Actualiza si ha habido un choche entre un asteroide y una nave. (Solo actualiza el asteroide)
*/
void updateAstersWithShipCol(Asteroide & aster, Asteroide & ship);

void updateAstersCol(Asteroide * asters, int util);

/*
    Esta función actualiza las colisiones entre un proyectil y asteroide.
*/
void updateProjsAsterCol(Projectile * projs, int & proj_util, Asteroide * asters, int ast_util);

/*
    Esta función es igual que updateAsterCol, pero con modificaciones para que sea
    apta para la nave.
*/
void updateShipCol(Asteroide & ship);

bool shootBulletPool(const Asteroide & ship, Projectile * projs, int & util, DamageType dm_ty);

#endif