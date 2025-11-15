#include "Camera.h"
#include <iostream>

Camera::Camera(v3_d pos, v3_d rot){
    this->pos = pos;
    this->rot = rot;
    this->updateRotMatrix();
    this->dist = (WIDTH/2)/(SDL_tan(this->fov/2));
}

void Camera::updateRotMatrix(){
    Matrix rotX = {{1, 0, 0},
    {0, SDL_cos(this->rot.x), SDL_sin(this->rot.x)}, 
    {0, -SDL_sin(this->rot.x), SDL_cos(this->rot.x)}};
    Matrix rotY = {{SDL_cos(this->rot.y), 0, -SDL_sin(this->rot.y)},
    {0, 1, 0},
    {SDL_sin(this->rot.y), 0, SDL_cos(this->rot.y)}};
    Matrix rotZ = {{SDL_cos(this->rot.z), SDL_sin(this->rot.z), 0},
    {-SDL_sin(this->rot.z), SDL_cos(this->rot.z), 0},
    {0, 0, 1}};

    this->rotMatrix = mMult(mMult(rotX, rotY),rotZ);
}

std::pair<v2_d,float> Camera::project(v3_d point){
    v3_d relPos = point - this->pos;
    Matrix rPM = {{relPos.x}, {relPos.y}, {relPos.z}};
    Matrix camPos = mMult(this->rotMatrix, rPM);

    v2_d projectedPoint;
    projectedPoint.x = (this->dist)/camPos[2][0] * camPos[0][0];
    projectedPoint.y = (this->dist)/camPos[2][0] * camPos[1][0];


    return std::make_pair(projectedPoint, (float)camPos[2][0]);
}

float Camera::normalizeDepth(float d){
    return (-2.0 * FAR * NEAR / (FAR - NEAR))/d  + ((FAR+NEAR)/(FAR-NEAR));
}

std::pair<std::vector<SDL_Vertex>, std::vector<float>> Camera::projectTri(Tri tri){
    std::vector<SDL_Vertex> projected;
    std::vector<float> depths;

    for(int i=0;i<3;i++){
        SDL_Vertex vert;
        std::pair<v2_d,float> pPoint = this->project(tri.verts[i]);

        vert.position.x = pPoint.first.x;
        vert.position.y = pPoint.first.y;
        vert.color.a = (float)tri.color.a;
        vert.color.r = (float)tri.color.r;
        vert.color.g = (float)tri.color.g;
        vert.color.b = (float)tri.color.b;

        projected.push_back(vert);
        depths.push_back(this->normalizeDepth(pPoint.second));
    }
    return std::make_pair(projected, depths);
}

Matrix mMult(Matrix a, Matrix b){

    int ra = a.size();
    int ca = a[0].size();
    int rb = b.size();
    int cb = b[0].size();

    if(ca != rb){
        std::__throw_invalid_argument("Invalid Matrix Dimensions.");
    }

    Matrix c(ra, std::vector<double>(cb));
    for(size_t i=0; i<ra;i++){
        for(size_t j=0;j<cb;j++){
            double sum = 0.0;
            for(size_t k=0;k<ca;k++){
                sum+=(a[i][k]*b[k][j]);
            }
            c[i][j]=sum;
        }
    }
    return c;
}