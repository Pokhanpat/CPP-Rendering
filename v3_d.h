#pragma once
#include <SDL3/SDL_stdinc.h>

class v3_d{
    public:
        double x,y,z;
        v3_d(double x, double y, double z);
        v3_d();

        v3_d operator+(const v3_d v);
        v3_d operator-(const v3_d v);
        v3_d operator*(const double s);
        v3_d operator/(const double s);

        double dot(const v3_d v);
        double mag();
        v3_d normalize();
        v3_d cross(const v3_d v);
};