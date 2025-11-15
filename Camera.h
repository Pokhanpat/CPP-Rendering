#pragma once
#include "v3_d.h"
#include "v2_d.h"
#include "Tri.h"
#include <vector>
#include <SDL3/SDL.h>

const double NEAR = 0.01;
const double FAR = 1000.0;
const int WIDTH = 1600;
const int HEIGHT = 900;

typedef std::vector<std::vector<double>> Matrix;

Matrix mMult(Matrix a, Matrix b);

class Camera{
    public:
        v3_d pos, rot;
        double fov = SDL_PI_D/2;
        double aspect_ratio = 16/9;
        double dist;
        Matrix rotMatrix;

        Camera(v3_d pos, v3_d rot);

        void updateRotMatrix();
        std::pair<v2_d,float> project(v3_d point);
        float normalizeDepth(float d);
        std::pair<std::vector<SDL_Vertex>, std::vector<float>> projectTri(Tri tri);

};