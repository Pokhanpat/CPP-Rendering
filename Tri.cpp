#include "Tri.h"

Tri::Tri(v3_d v1, v3_d v2, v3_d v3, int r, int g, int b){
    this->verts[0]=v1;
    this->verts[1]=v2;
    this->verts[2]=v3;
    this->color.r = r;
    this->color.g = g;
    this->color.b = b;
    this->color.a = 255;
}

v3_d Tri::normal(){
    v3_d u = verts[1] - verts[0];
    v3_d v = verts[2] - verts[0];

    v3_d n = u.cross(v);
    return n.normalize();
}