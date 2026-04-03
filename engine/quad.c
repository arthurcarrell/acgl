

#include "quad.h"
#include "renderer.h"
Quad quad_create_v(Vertex *vertices) {
  Quad quad = (Quad){0};
  for (int i = 0; i < 4; i++) {
    quad.vertices[i] = vertices[i];
  }
  return quad;
}
void quad_upload(Renderer *renderer, Quad *quad) {
  renderer_push_vert(renderer, quad->vertices, 4, (int[]){0, 1, 3, 1, 2, 3}, 6);
}
