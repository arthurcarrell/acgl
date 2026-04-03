#ifndef QUAD_H
#define QUAD_H

#include "renderer.h"
#include "vertex.h"
typedef struct Quad {
  Vertex vertices[4];
} Quad;

Quad quad_create_v(Vertex *vertices);
void quad_upload(Renderer *renderer, Quad *quad);
#endif
