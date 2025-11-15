#include <iostream>
#include <SDL3\SDL.h>
#include "Renderer.h"

const int FPS = 60;

bool init();
bool update();
void cleanup();

SDL_Window* win;
SDL_Renderer* renderer;
Scene s;
Object o;
Camera c(v3_d(0, 0, 0), v3_d(0, 0, 0));
Renderer r;

int main(int, char**){
    int deltaT = 1000/FPS;
    if(!init()){return 1;}
    r.init(renderer);
    Tri t(v3_d(100, 100, 100), v3_d(200, 100, 100), v3_d(150, 200, 100));
    t.color.r = 255;
    o.tris.push_back(t);
    s.objects.push_back(o);

    while(update()){
        SDL_Delay(deltaT);
    }

    cleanup();
}

bool init(){
    if(SDL_Init(SDL_INIT_VIDEO)<0){
        std::cout << "SDL Video Initialization Failed: " << SDL_GetError() << std::endl;
        return false;
    }

    win = SDL_CreateWindow("Test", WIDTH, HEIGHT, 0);
    if(!win){
        std::cout << "Failed to create window: " << SDL_GetError() << std::endl;
        return false;
    }

    renderer = SDL_CreateRenderer(win, NULL);
    if(!renderer){
        std::cout << "Failed to create renderer: " << SDL_GetError() << std::endl;
        return false;
    }

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
    SDL_RenderClear(renderer);
    return true;
}

void cleanup(){
    SDL_DestroyWindow(win);
    r.~Renderer();
    SDL_Quit();
}

bool update(){
    SDL_Event e;

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
    SDL_RenderClear(renderer);

    r.update(s, c);
    c.pos = c.pos - v3_d(0, 0, 0);
    c.updateRotMatrix();

    while(SDL_PollEvent(&e)!=0){
        switch(e.type){
            case SDL_EVENT_QUIT:
                return false;
        }
    }
    SDL_RenderPresent(renderer);
    return true;
}