#include "Pintar.h"

void DrawPoli(const PoliReg & poli, const Color & c){
    int sides = poli.getLados();

    for(int i = 0; i < sides - 1; i++){
        DrawLine(poli.getVertice(i).getX(), poli.getVertice(i).getY(), poli.getVertice(i + 1).getX(), poli.getVertice(i + 1).getY(), c);
    }

    DrawLine(poli.getVertice(sides - 1).getX(), poli.getVertice(sides - 1).getY(), poli.getVertice(0).getX(), poli.getVertice(0).getY(), c);
}

void DrawAster(const Asteroide & aster, const Color & c){
    DrawPoli(aster.getRoc(), c);
}

void DrawProjectile(const Projectile & proj){
    switch (proj.getDamType())
    {
    case DamageType::NORMAL:
        DrawAster(proj.getAster(), PURPLE);
        break;
    case DamageType::EXPLOSIVE:
        DrawAster(proj.getAster(), RED);
        break;
    case DamageType::FREEZING:
        DrawAster(proj.getAster(), BLUE);
        break;
    }
}

void drawAsters(Asteroide const * const aster, int used, const Color & c){
    assert(used >= 0 && used <= MAX_ASTER);
    for(int i = 0; i < used; i++)
        if(aster[i].isActive())
            DrawAster(aster[i], c);
}

void drawProjectiles(Projectile const * const proj, int used){
    assert(used >= 0 && used <= MAX_PROJECTILES);
    for(int i = 0; i < used; i++)
        if(proj[i].isActive())
            DrawProjectile(proj[i]);
}

void drawTextWithCentPoint(const char text[], Punto2D point, int font_size, Color c){
    DrawText(text, point.getX() - MeasureText(text, font_size)/2, point.getY() - font_size/3, font_size, c);
}

void showGameOverMessage(){
    drawTextWithCentPoint(GAME_OVER_MESS, Punto2D(MAX_X/2, MAX_Y/2), BIG_FONT, RED);
}

//para los arrays