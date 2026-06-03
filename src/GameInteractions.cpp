#include "GameInteractions.h"

/*
    Comprueba si en la piscina de balas en un índice una bala está desactivada, si es el caso la mueve fuera del rango de util
*/
void tryReduceBulletPoolInIndex(Projectile * projs, int index, int & util){
    assert(index >= 0 && index < util);
    assert(util > 0 && util <= MAX_PROJECTILES);
    if(!projs[index].isActive()){   //si el projectil i se desactivó ha colisionado y se tiene que mover en la piscina de balas
        if(index != util - 1){
            Projectile swap = projs[index];
            projs[index] = projs[util - 1];
            projs[util - 1] = swap;
        }
        util--;
    }
}

void controlAsterBoundries(Asteroide & aster){
    if(aster.isOutOfLim(Dimentions::HORIZONTAL, 0, MAX_X))
        aster.bounceWithLimit(Dimentions::HORIZONTAL);
    else if(aster.isOutOfLim(Dimentions::VERTICAL, 0, MAX_Y))
        aster.bounceWithLimit(Dimentions::VERTICAL);
}

void controlAstersBoundries(Asteroide * asters, int util){
    for(int i = 0; i < util; i++)
        if(asters[i].isActive())
            controlAsterBoundries(asters[i]);
}

void controlProjBoundries(Projectile & proj){
    if(proj.getAster().isOutOfLim(Dimentions::VERTICAL, 0, MAX_Y))
        proj.deactivate();
}

void controlProjsBoundries(Projectile * projs, int & util){
    assert(util >= 0 && util <= MAX_PROJECTILES);
    for(int i = util - 1; i >= 0; i--)
        if(projs[i].isActive()){
            controlProjBoundries(projs[i]);
            tryReduceBulletPoolInIndex(projs, i, util); //Si ha salido de la pantalla reducimos el número de balas útiles
        }
}

/*
    Actualiza si ha habido un choche entre un asteroide y una nave. (Solo actualiza el asteroide)
*/
void updateAstersWithShipCol(Asteroide & aster, Asteroide & ship){
    if(aster.isActive() && ship.isActive() && aster.colision(ship)){
        aster.deactivate();
        ship.damageElseDestroy();
    }
}

void updateAsterCol(Asteroide & aster, Asteroide * asters, int util){
    assert(util >= 0 && util <= MAX_ASTER);
    if(aster.isActive()){
        Asteroide * touched_ptr = aster.searchAsterCol(asters, util);
        if(touched_ptr != nullptr){
            aster.swapSpeeds(*touched_ptr);
        }
    }
}

void updateAstersCol(Asteroide * asters, int util){
    for(int i = 0; i < util; i++)
        if(asters[i].isActive())
            updateAsterCol(asters[i], asters + i + 1, util - (i + 1));
}

/*
    Esta función actualiza la física de un projectil, incluyendo si este ha chocado o no con algún asteroide en el campo.
*/
void updateProjectAsterCol(Projectile & proj, Asteroide * aster, int ast_util){
    assert(ast_util >= 0 && ast_util <= MAX_ASTER);
    if(proj.isActive()){
        Asteroide * touched_ptr = proj.searchAsterColInteract(aster, ast_util);

        if(touched_ptr != nullptr){
            proj.impact(*touched_ptr);
            proj.deactivate();
        }
    }
}

void updateProjsAsterCol(Projectile * projs, int & proj_util, Asteroide * asters, int ast_util){
    for(int i = proj_util - 1; i >= 0; i--)
        if(projs[i].isActive()){
            updateProjectAsterCol(projs[i], asters, ast_util);
            tryReduceBulletPoolInIndex(projs, i, proj_util);    //Si ha habido una colision el proyectil se debe mover en el array.
        }
}

void updateShipCol(Asteroide & ship){
    if(ship.isActive()){
        controlAsterBoundries(ship);
    }
}

bool shoot(const Asteroide & ship, Projectile & proj, DamageType dm_ty){
    bool success = ship.isActive() && !proj.isActive();
    if(success){
        proj.setDamageType(dm_ty);
        proj.setPosition(ship.getRoc().getCentro());
        proj.activate();
    }

    return success;
}

bool shootBulletPool(const Asteroide & ship, Projectile * projs, int & util, DamageType dm_ty){
    assert(util >= 0 && util <= MAX_PROJECTILES);
    bool success = shoot(ship, projs[util], dm_ty);

    if(success)
        util++;

    return success;
}