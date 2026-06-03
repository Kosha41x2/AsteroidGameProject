#include "PoliReg.h"

const float PoliReg::MAX_RADIO = 600.0;
const float PoliReg::MIN_RADIO = 3.0;
const int PoliReg::MAX_VERT = 30;
const int PoliReg::MIN_VERT = 3;

void PoliReg::deleteMem(){
    if(vertices != nullptr)
        delete [] vertices;
}

void PoliReg::reserveMem(){
    vertices = new Punto2D [N];
}

void PoliReg::copy(const PoliReg & other){
    N = other.N;    //Se copia por seguridad, pero siempre hay que redimensionar antes y por lo tanto cambiar la N.
    radio = other.radio;    //como other y el objeto implícito son de la misma clase podemos acceder a los datos miembros directamente.
    centro = other.centro;

    for(int i = 0; i < N; i++){
        vertices[i] = other.vertices[i];
    }
}

void PoliReg::changeVertN(int delta){
    int n = N + delta;
    if (n >= MIN_VERT && n <= MAX_VERT){
        N = n;
        deleteMem();
        reserveMem();
        calculateVert();
    }
}


void PoliReg::calculateVert(){

    /*
        Inicialmente había definido el primer punto como vertices[0] = Punto2D(centro.getX(), centro.getY() + radio);
        porque me parecía más estético, pero no me pasaba las pruebas de rotación así
    */

    vertices[0] = Punto2D(centro.getX() + radio, centro.getY());
    float rads = 2 * M_PI / N;    //calculamos en radianes los grados que hay que rotar entre cada punto
    
    for(int i = 1; i < N; i++){
        vertices[i] = vertices[i - 1];
        vertices[i].rotar(centro, rads);
    }
}

PoliReg::PoliReg(): radio(MIN_RADIO), centro(Punto2D(0, 0)), vertices(nullptr), N(MIN_VERT){
    deleteMem();
    reserveMem();
    calculateVert();
}

PoliReg::PoliReg(int n_vert, const Punto2D & center, float rad): centro(center), vertices(nullptr), radio(MIN_RADIO), N(MIN_VERT){
    if(MIN_RADIO <= rad && rad <= MAX_RADIO)
        radio = rad;

    if(MIN_VERT <= n_vert && n_vert <= MAX_VERT)
        N = n_vert;
    
    deleteMem();
    reserveMem();
    
    calculateVert();
}

PoliReg::PoliReg(const PoliReg & other):vertices(nullptr){
    N = other.N;
    deleteMem();
    reserveMem();
    copy(other);
}

void PoliReg::agregaVertice(){
    changeVertN(1);
}

void PoliReg::eliminaVertice(){
    changeVertN(-1);
}

void PoliReg::expande(float delta){
    if(radio + delta >= MIN_RADIO && radio + delta <= MAX_RADIO){
        radio += delta;
        calculateVert();
    }
}

void PoliReg::contrae(float delta){
    expande(-delta);
}

bool PoliReg::colision(const PoliReg & other) const{
    bool is_p_different = this != &other;

    float threashold = radio + other.radio;
    bool is_overlapping = centro.distancia(other.centro) <= threashold;

    return is_p_different && is_overlapping;
}

void PoliReg::mover(float dx, float dy){
    centro.mover(dx, dy);

    for(int i = 0; i < N; i++){
        vertices[i].mover(dx, dy);
    }
}

void PoliReg::rotar(float rad){
    for(int i = 0; i < N; i++){
        vertices[i].rotar(centro, rad);
    }
}

std::string PoliReg::toString() const {
    std::string center_s = "@centro " + std::to_string(centro.getX()) + " " + std::to_string(centro.getY()) + "\n";

    std::string radio_s = "@radio " + std::to_string(radio) + "\n";

    std::string vertex_n_s = "@vertices " + std::to_string(N) + "\n";

    std::string final_s = center_s + radio_s + vertex_n_s;

    for(int i = 0; i < N; i++)
        final_s += vertices[i].toString() + "\n";

    return final_s;
}

PoliReg::~PoliReg(){
    deleteMem();
}

//No tiene mucho sentido meter setters, porque ya tenemos métodos que limitan al usuario a usar la clase como queremos, pero sí tiene sentido usar getters.

float PoliReg::perimetro() const{
    float side_length = vertices[0].distancia(vertices[1]);
    return side_length * N;
}

float PoliReg::getRadio() const{
    return radio;
}

int PoliReg::getLados() const{
    return N;
}

const Punto2D & PoliReg::getVertice(int index) const{
    return vertices[index];
}

const Punto2D & PoliReg::getCentro() const{
    return centro;
}

PoliReg& PoliReg::operator= (const PoliReg & other){
    if(this != &other){
        N = other.N;
        deleteMem();
        reserveMem();
        copy(other);
    }
    
    return *this;
}

std::ostream& operator<<(std::ostream & out, const PoliReg & p){
    out << "@centro " << p.centro << std::endl
        << "@radio " << p.radio << std::endl
        << "@vertices " << p.N << std::endl;

    for(int i = 0; i < p.N; i++){
        out << p.vertices[i] << std::endl;
    }
    return out;
}

std::istream& operator>>(std::istream & in, PoliReg & p){
    std::string s_format;

    in >> s_format >> p.centro >>
            s_format >> p.radio >>
            s_format >> p.N;

    p.deleteMem();
    p.reserveMem();

    for(int i = 0; i < p.N; i++){
        in >> p.vertices[i];
    }

    return in;
}

bool PoliReg::operator==(const PoliReg & other) const{
    bool is_eq = other.N == N && other.radio == radio;

    for(int i = 0; i < N && is_eq; i++){
        is_eq = vertices[i] == other.vertices[i];
    }

    return is_eq;
}

bool PoliReg::operator<(const PoliReg & other) const{
    return perimetro() < other.perimetro();
}

