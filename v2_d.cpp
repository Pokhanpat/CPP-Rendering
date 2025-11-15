#include "v2_d.h"

v2_d::v2_d(double x, double y){
    this->x = x;
    this->y = y;
}

v2_d::v2_d(){
    this->x=0;
    this->y=0;
}

v2_d v2_d::operator+(v2_d v){
    return v2_d(this->x + v.x, this->y + v.y);
}
v2_d v2_d::operator-(v2_d v){
    return v2_d(this->x - v.x, this->y - v.y);
}
v2_d v2_d::operator*(double s){
    return v2_d(this->x*s, this->y*s);
}
v2_d v2_d::operator/(double s){
    return v2_d(this->x/s, this->y/s);
}

double v2_d::dot(v2_d v){
    return (this->x * v.x) + (this->y * v.y);
}

double v2_d::mag(){
    return SDL_sqrt(this->dot(*this));
}

v2_d v2_d::normalize(){
    return (*this)/(this->mag());
}