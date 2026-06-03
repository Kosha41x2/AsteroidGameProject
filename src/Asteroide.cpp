#include "Asteroide.h"

bool Asteroide::spawn_grid[Asteroide::GRID_ROWS][Asteroide::GRID_COLS] = {false};

int genRandomN(int min, int max){    //Preguntar por esta función, si debería estar aquí o en un módulo auxiliaar
    return random() % (max - min) + min;
}

float genRandomF(float min, float max){
    return genRandomN(min * FLOAT_PRESITION, max * FLOAT_PRESITION)/(float)FLOAT_PRESITION;
}

bool Asteroide::topSpeedLim(){  //La razón por la cual este método no está integrado en setVelocidad() es porque esta misma estructura se usa en el constructor sim param.
    bool is_out_lim = veloc.module() > MAX_VEL;

    if (is_out_lim){
        veloc.normalize().scale(MAX_VEL);  //Parece lioso, pero lo único que hago es convertir la velocidad en un vecotor con la misma dirección y módulo topado
    }
    
    return is_out_lim;
}

bool Asteroide::topRadLim(){
    bool is_too_hi = giro > MAX_GIRO;
    bool is_too_lo = giro < -MAX_GIRO;

    if(is_too_hi)
        giro = MAX_GIRO;

    if(is_too_lo)
        giro = -MAX_GIRO;

    return is_too_hi || is_too_lo;
}

Asteroide::Asteroide(){
    activated = true;
    randomize();
}

void Asteroide::randomize(){
    int vert_n = genRandomN(MIN_VERT, MAX_VERT);
    float radio = (float)genRandomN(round(MIN_RANDOM_SIZE), round(MAX_RANDOM_SIZE));

    Punto2D speed;    //genera un punto random y lo normalizo para obtener una direccion random
    speed.normalize().scale(genRandomF(MIN_RANDOM_VEL, MAX_RANDOM_VEL)); //Lo escalamon por un número random entre 0 y la velocidad máxima
    veloc = speed;  //Como tenemos asegurado que el modulo está en tre 0 y 6 no hace falta llmar a topSpeedLim.

    giro = genRandomF(MIN_RANDOM_GIRO, MAX_RANDOM_GIRO);

    int grid_rows = floor(MAX_X/(MAX_RANDOM_SIZE*2));
    int grid_col = floor(MAX_Y/(MAX_RANDOM_SIZE*2));


    /*
        Se genera una posición random en un grid, donde la fila va de 0 a el máximo de columnas - 1
        y los mismo para las filas.
    */

    int row;
    int col;

    do{
        row = genRandomN(0, grid_rows);
        col = genRandomN(0, grid_col);
    }while (spawn_grid[row][col]);

    spawn_grid[row][col] = true;
    

    /*
        Para colocar el centro hacemos la columna y fila elegida x el tamaño de las filas, que es lo 
        mismo que el tamaño del radio máximo x 2 y le sumamos el tamaño /2, así si tenemos la columna 0 y
        fila 0, tendremos el poligono a 
    */
    Punto2D center(row * MAX_RANDOM_SIZE*2 + MAX_RANDOM_SIZE, col * MAX_RANDOM_SIZE*2 + MAX_RANDOM_SIZE);

    roca = PoliReg(vert_n, center, radio);
}

Asteroide::Asteroide(const PoliReg & pol, const Punto2D & vel, float rads = 10): giro(rads), veloc(vel), roca(pol){
    activated = true;
    topSpeedLim();
    topRadLim();
}

void Asteroide::mover(){
    roca.mover(veloc.getX(), veloc.getY());
}

void Asteroide::rotar(){
    roca.rotar(giro);
}

bool Asteroide::colision(const Asteroide & other) const{
    return roca.colision(other.roca);
}

bool Asteroide::isOutOfLim(Dimentions axis, int lower_lim, int upper_lim) const{
    int position;
    if(axis == Dimentions::HORIZONTAL)
        position = roca.getCentro().getX();
    else
        position = roca.getCentro().getY();

    bool is_high = position + roca.getRadio() >= upper_lim;
    bool is_low = position - roca.getRadio() <= lower_lim;

    return is_high || is_low;
}

void Asteroide::swapSpeeds(Asteroide & other){
    Punto2D store_sp = veloc;
    veloc = other.veloc;
    other.veloc = store_sp;
}

void Asteroide::bounceWithLimit(Dimentions axis){
    //Podríamos hacerlo con setVelocidad, pero nos ahorraremos la comprobación de que el valor sea valido,
    // ya que solo cambiamos el signo, el módulo no pasará del tope

    if(axis == Dimentions::HORIZONTAL)
        veloc.setXY(-veloc.getX(), veloc.getY());
    else
        veloc.setXY(veloc.getX(), -veloc.getY());
}

Asteroide * Asteroide::searchAsterCol(Asteroide * interatable, int util) const{
    bool found = false;
    Asteroide * touched = nullptr;

    for(int i = 0; i < util && !found; i++){
        if(interatable[i].isActive() && colision(interatable[i])){
            found = true;
            touched = &interatable[i];
        }
    }

    return touched;
}

void Asteroide::recieveHit(){
    roca.eliminaVertice();
}

void Asteroide::scaleSpeed(float factor){
    veloc.scale(factor);
    topSpeedLim();
}

void Asteroide::damageElseDestroy(){
    if(roca.getLados() == MIN_VERT)
        deactivate(); 
    else
        recieveHit();
}

void Asteroide::deactivate(){
    activated = false;
}

void Asteroide::activate(){
    activated = true;
}

bool Asteroide::isActive() const{
    return activated;
}

void Asteroide::setVelocidad(const Punto2D & new_vel){
    veloc = new_vel;
    topSpeedLim();
}

void Asteroide::setPosition(Punto2D pos){
    roca.mover(pos.getX() - roca.getCentro().getX(), pos.getY() - roca.getCentro().getY());
}

void Asteroide::setRad(float rad){
    giro = rad;
    topRadLim();
}

float Asteroide::getRad() const{
    return giro;
}

const Punto2D & Asteroide::getVel() const{
    return veloc;
}

const PoliReg & Asteroide::getRoc() const{
    return roca;
}