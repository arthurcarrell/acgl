// glad
#include "triangle.h"
#include "renderer.h"
#include "types.h"
#include <glad/glad.h>
#include <stddef.h>

void triangle_update_verticies(Triangle *t, Vertex vt[3]) {
  for (int i = 0; i < 3; i++) {
    t->vertices[i] = vt[i];
  }
};

Triangle triangle_create_v(Vertex vt[3]) {
  Triangle triangle = (Triangle){0};
  triangle_update_verticies(&triangle, vt);
  return triangle;
}

Triangle triangle_create_pc(Vec3 points[3], FColor colors[3]) {
  Triangle triangle = (Triangle){0};
  for (int i = 0; i < 3; i++) {
    triangle.vertices[i] = (Vertex){points[i], colors[i]};
  }

  return triangle;
}

void triangle_upload(Triangle *triangle, Renderer *renderer) {
  renderer_push_vert(renderer, triangle->vertices, 3, (int[]){0, 1, 2}, 3);
}
