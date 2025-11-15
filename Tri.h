#pragma once
#include "v3_d.h"
#include <vector>
#include <SDL3/SDL_pixels.h>


class Tri{
    public:
        v3_d verts[3];
        SDL_Color color;
        Tri(v3_d v1, v3_d v2, v3_d v3, int r=0, int g=0, int b=0);
        v3_d normal();
};

typedef struct{
    std::vector<Tri> tris;
} Object;
typedef struct{
    std::vector<Object> objects;
} Scene;
