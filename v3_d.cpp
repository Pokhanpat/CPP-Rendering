#include "v3_d.h"

v3_d::v3_d(double x, double y, double z){
    this->x = x;
    this->y = y;
    this->z = z;
}
v3_d::v3_d(){
    this->x=0;
    this->y=0;
    this->z=0;
}

v3_d v3_d::operator+(v3_d v){
    return v3_d(this->x + v.x, this->y + v.y, this->z + v.z);
}
v3_d v3_d::operator-(v3_d v){
    return v3_d(this->x - v.x, this->y - v.y, this->z - v.z);
}
v3_d v3_d::operator*(double s){
    return v3_d(this->x*s, this->y*s, this->z*s);
}
v3_d v3_d::operator/(double s){
    return v3_d(this->x/s, this->y/s, this->z/s);
}

double v3_d::dot(v3_d v){
    return (this->x * v.x) + (this->y * v.y) + (this->z * v.z);
}

double v3_d::mag(){
    return SDL_sqrt(this->dot(*this));
}

v3_d v3_d::normalize(){
    return (*this)/(this->mag());
}

v3_d v3_d::cross(v3_d v){
    return v3_d(
        (this->y * v.z) - (this->z * v.y), 
        (this->z * v.x) - (this->x * v.z),
        (this->x * v.y) - (this->y * v.x));
}