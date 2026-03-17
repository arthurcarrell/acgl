#ifndef RENDERER_H
#define RENDERER_H

#include "shader_program.h"
#include "vertex.h"

#define RENDERER_MAX_VERTICES 1000

// the intermediate layer between OpenGL and my program
typedef struct Renderer {
  Vertex buffer[RENDERER_MAX_VERTICES];
  int n_vertices;
  unsigned int VAO;
  unsigned int VBO;
  ShaderProgram shader_program;
  bool updated_buffer;
} Renderer;

Renderer renderer_create();
void renderer_push_vert(Renderer *renderer, Vertex *verticies, int n_vertices);
void renderer_empty(Renderer *renderer);
void renderer_render(Renderer *renderer);
void renderer_flush(Renderer *renderer);
#endif
