#pragma once
#include "Camera.h"
#include "Tri.h"
#include <limits>
#include <iterator>
#include <algorithm>
#include <cmath>

int minElement(const std::vector<float>& input);
int maxElement(const std::vector<float>& input);

class Renderer{
    public:
        SDL_Renderer* renderer;
        Renderer();
        void init(SDL_Renderer* renderer);
        SDL_Texture* frameBuffer;
        std::vector<float> depthBuffer;
        void renderScene(Scene s, Camera c, void* pixel, int pitch);
        void update(Scene s, Camera c);
        ~Renderer();
};