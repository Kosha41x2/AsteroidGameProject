#include "Projectile.h"

Projectile::Projectile(): dam_ty(DamageType::NORMAL),
    aster(PoliReg(VERT_N, Punto2D(0, 0), PROJECT_SIZE), Punto2D(0, -PROJECT_SPEED), 0) //Los proyectiles se generan con unas carácterísticas muy específicas, porque todos tienen la misma forma y velocidad
{
    aster.deactivate();
}


Projectile::Projectile(DamageType dm_tp): dam_ty(dm_tp), 
    aster(PoliReg(VERT_N, Punto2D(0, 0), PROJECT_SIZE), Punto2D(0, -PROJECT_SPEED), 0) //Los proyectiles se generan con unas carácterísticas muy específicas, porque todos tienen la misma forma y velocidad
{
    aster.deactivate();
}

bool Projectile::colision(const Asteroide & target) const{
    return aster.colision(target);
}

void Projectile::activate(){
    aster.activate();
}

void Projectile::deactivate(){
    aster.deactivate();
}

bool Projectile::isActive() const{
    return aster.isActive();
}

void Projectile::setDamageType(DamageType dm_tp){
    dam_ty = dm_tp;
}


const Asteroide & Projectile::getAster() const{
    return aster;
}

DamageType Projectile::getDamType() const{
    return dam_ty;
}

void Projectile::mover(){
    aster.mover();
}

void Projectile::impact(Asteroide & target) const{
    switch (dam_ty){
    case DamageType::NORMAL:
        target.damageElseDestroy();
        break;
    case DamageType::FREEZING:
        target.scaleSpeed(FREEZING_FACTOR);
        target.damageElseDestroy();
        break;
    case DamageType::EXPLOSIVE:
        target.deactivate();
    default:
        break;
    }
}

Asteroide * Projectile::searchAsterColInteract(Asteroide * interactalbe, int util) const{
    return aster.searchAsterCol(interactalbe, util);
}

void Projectile::setPosition(const Punto2D & pos){
    aster.setPosition(pos);
}