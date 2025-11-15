#pragma once
#include <SDL3/SDL_stdinc.h>

class v2_d{
    public:
        double x,y;
        v2_d(double x, double y);
        v2_d();

        v2_d operator+(const v2_d v);
        v2_d operator-(const v2_d v);
        v2_d operator*(const double s);
        v2_d operator/(const double s);

        double dot(const v2_d v);
        double mag();
        v2_d normalize();
        v2_d cross(const v2_d v);
};