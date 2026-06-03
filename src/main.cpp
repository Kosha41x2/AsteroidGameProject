#include "GameInteractions.h"
#include "Pintar.h"

void updateInputs(){

}

int main(){
    Asteroide campoAsteroides[MAX_ASTER];
    int uAst = MAX_ASTER;
    Projectile disparos[MAX_PROJECTILES];
    int uDisp = 0;

    //Esta variable guarda el tiempo restante para poder disparar el siguiente proyectil. (El número al que tiene que llegar depende del proyectil que se quiera disparar)
    int shooting_curr_cool = 0;

    PoliReg ship_shape(PoliReg(SHIP_LIVES + 2, Punto2D(INITIAL_SHIP_X, INITIAL_SHIP_Y), SHIP_SIZE));
    Asteroide nave(ship_shape, Punto2D(0, 0), 0);

    /*
        Hacemos que los asteroides no se puedan solapar al aparecer, randomizamos su posición si estos chocan con alguno
        de los siguientes asteroides en el campo. 
    */

    InitWindow(MAX_X, MAX_Y, TITTLE);
    ToggleFullscreen();

    while (!WindowShouldClose()){
        if(IsKeyPressed(KEY_ENTER))
            ToggleFullscreen();

        if(IsKeyDown(KEY_LEFT))
            nave.setVelocidad(LEFT);
        else if(IsKeyDown(KEY_RIGHT))
            nave.setVelocidad(RIGHT);
        else if(IsKeyDown(KEY_UP))
            nave.setVelocidad(UP);
        else if(IsKeyDown(KEY_DOWN))
            nave.setVelocidad(DOWN);
        else
            nave.setVelocidad(Punto2D(0, 0));  

        bool shooting_success = true;

        //Controlamos el cooldown de los proyectiles
        if(shooting_curr_cool < EXPLO_PROJ_COOLD)
            shooting_curr_cool++;

        if(IsKeyPressed(KEY_C) && shooting_curr_cool >= NORMAL_PROJ_COOLDOWN){
            shooting_success = shootBulletPool(nave, disparos, uDisp, DamageType::NORMAL);
            shooting_curr_cool = 0;
        }
        else if(IsKeyPressed(KEY_X) && shooting_curr_cool >= FREEZ_PROJ_COOLD){
            shooting_success = shootBulletPool(nave, disparos, uDisp, DamageType::FREEZING);
            shooting_curr_cool = 0;
        }
        else if(IsKeyPressed(KEY_Z) && shooting_curr_cool >= EXPLO_PROJ_COOLD){
            shooting_success = shootBulletPool(nave, disparos, uDisp, DamageType::EXPLOSIVE);
            shooting_curr_cool = 0;
        }

        if(!shooting_success && nave.isActive())
            std::cerr << "La bullet pool se ha acabado antes de lo esperado." << std::endl;

        updateShipCol(nave);
        
        /*
            Actualizamos la física de todos los asteroides con los asteroides que quedan, para no procesar una interacción
            dos veces, ya que si procesasemos con campoAsteroides y uAst enteros en cada interacción podríamos procesar la
            misma interacción 2 veces.
        */

        for(int i = 0; i < uAst; i++){
            updateAstersWithShipCol(campoAsteroides[i], nave);
        }
        updateAstersCol(campoAsteroides, uAst);
        controlAstersBoundries(campoAsteroides, uAst);
        
        updateProjsAsterCol(disparos, uDisp, campoAsteroides, uAst);
        controlProjsBoundries(disparos, uDisp);

        if(nave.isActive())
            nave.mover();

        for(int i = 0; i < uAst; i++){
            if(campoAsteroides[i].isActive()){
                campoAsteroides[i].mover();
                campoAsteroides[i].rotar();
            }
        }

        for(int i = 0; i < uDisp; i++){
            if(disparos[i].isActive())
                disparos[i].mover();
        }

        BeginDrawing();

        drawAsters(campoAsteroides, uAst, BLACK);

        if(nave.isActive())
            DrawAster(nave, GRAY);

        drawProjectiles(disparos, uDisp);

        if(!nave.isActive())
            showGameOverMessage();

        ClearBackground(WHITE);

        EndDrawing();
    }  
}