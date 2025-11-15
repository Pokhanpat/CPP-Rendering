#include "Renderer.h"
#include<iostream>

Renderer::Renderer(){
    this->renderer = nullptr;
    this->depthBuffer = std::vector<float>(WIDTH*HEIGHT, std::numeric_limits<float>::infinity());
}

void Renderer::init(SDL_Renderer* r){
    this->renderer = r;
    this->frameBuffer = SDL_CreateTexture(r, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);
}

void Renderer::update(Scene s, Camera c){
    SDL_DestroyTexture(this->frameBuffer);
    this->frameBuffer = SDL_CreateTexture(this->renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);
    std::fill(this->depthBuffer.begin(), this->depthBuffer.end(), std::numeric_limits<float>::infinity());
    void* pixel;
    int pitch;
    SDL_LockTexture(this->frameBuffer, NULL, &pixel, &pitch);
    this->renderScene(s, c, pixel, pitch);
    SDL_UnlockTexture(this->frameBuffer);
    SDL_RenderTexture(this->renderer, this->frameBuffer, NULL, NULL);
}

void Renderer::renderScene(Scene s, Camera c, void* pixel, int pitch){
    for(Object& o: s.objects){
        for(Tri& t: o.tris){
            std::pair<std::vector<SDL_Vertex>, std::vector<float>> projected = c.projectTri(t);
            std::vector<float> xvals = {projected.first[0].position.x, projected.first[1].position.x, projected.first[2].position.x};
            std::vector<float> yvals = {projected.first[0].position.y, projected.first[1].position.y, projected.first[2].position.y};
            std::vector<float> depths = {projected.second[0], projected.second[1], projected.second[2]};

            int xMin = static_cast<int>(std::round(minElement(xvals)));
            xMin = xvals[xMin];
            int xMax = static_cast<int>(std::round(maxElement(xvals)));
            xMax = xvals[xMax];
            int yMin = static_cast<int>(std::round(minElement(yvals)));
            yMin = yvals[yMin];
            int yMax = static_cast<int>(std::round(maxElement(yvals)));
            yMax = yvals[yMax];

            if(xMin<0){xMin=0;}
            if(xMax>WIDTH){xMax=WIDTH-1;}
            if(yMin<0){yMin=0;}
            if(yMax>HEIGHT){yMax=HEIGHT-1;}

            v2_d a(xvals[0], yvals[0]);
            v2_d b(xvals[1], yvals[1]);
            v2_d c(xvals[2], yvals[2]);
            v2_d v0 = b-a;
            v2_d v1 = c-a;
            float d00 = v0.dot(v0);
            float d01 = v0.dot(v1);
            float d11 = v1.dot(v1);
            float denom = d00 * d11 - d01 * d01;

            for(int i=xMin;i<=xMax;i++){
                for(int j=yMin;j<=yMax;j++){
                    v2_d p((float)(i) + 0.5, (float)(j) + 0.5);
                    v2_d v2 = p - a;
                    float d20 = v2.dot(v0);
                    float d21 = v2.dot(v1);

                    float v = (d11 * d20 - d01 * d21)/denom;
                    float w = (d00 * d21 - d01 * d20)/denom;
                    float u = 1.0 - v - w;

                    if(u>=0 && v>=0 && w>=0){
                        float depth = u*depths[0] + v*depths[1] + w*depths[2];
                        if(depth<this->depthBuffer[j*WIDTH + i]){
                            Uint32* fb = (Uint32*) pixel;
                            Uint32 color = SDL_MapRGBA(SDL_GetPixelFormatDetails(SDL_PIXELFORMAT_RGBA8888), NULL, t.color.r, t.color.g, t.color.b, t.color.a);
                            fb[j*(pitch/4) + i] = color;
                            depthBuffer[j*WIDTH + i] = depth;
                        }
                    }
                }
            }
        }
    }
}

Renderer::~Renderer(){
    this->depthBuffer.clear();
    SDL_DestroyRenderer(renderer);
}

int minElement(const std::vector<float>& input){
    auto ptrMinElement = std::min_element(input.begin(), input.end());
    return std::distance(input.begin(), ptrMinElement);
}
int maxElement(const std::vector<float>& input){
    auto ptrMaxElement = std::max_element(input.begin(), input.end());
    return std::distance(input.begin(), ptrMaxElement);
}