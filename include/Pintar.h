#ifndef PINTAR_H
#define PINTER_H

#include "raylib.h"
#include "PoliReg.h"
#include "Projectile.h"
#include "cassert"

const char GAME_OVER_MESS[] = "GAME OVER";
const int BIG_FONT = 120;
const int MID_FONT = 60;
const int SMALL_FONT = 30;

void showGameOverMessage();

void DrawAster(const Asteroide & aster, const Color & c);
void DrawProjectile(const Projectile & proj);

void drawAsters(Asteroide const * const aster, int used, const Color & c);
void drawProjectiles(Projectile const * const proj, int used);

#endif