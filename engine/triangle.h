#ifndef TRIANGLE_H
#define TRIANGLE_H
#include "renderer.h"
#include "types.h"
#include "vertex.h"
typedef struct {
  Vertex vertices[3];
} Triangle;

Triangle triangle_create_v(Vertex verticies[3]);
Triangle triangle_create_pc(Vec3 points[3], FColor colors[3]);
void triangle_update_verticies(Triangle *triangle, Vertex verticies[3]);
void triangle_upload(Triangle *triangle, Renderer *renderer);
#endif
