#ifndef RENDERER_H
#define RENDERER_H

#include "sdl.h"
#include "shader_program.h"
#include "types.h"
#include "vertex.h"

#define RENDERER_MAX_VERTICES 1000
#define RENDERER_MAX_INDICES RENDERER_MAX_VERTICES
// the intermediate layer between OpenGL and my program
typedef struct Renderer {
  Vertex buffer[RENDERER_MAX_VERTICES];
  int ind_buffer[RENDERER_MAX_INDICES];
  int n_vertices;
  int n_indices;
  unsigned int VAO;
  unsigned int VBO;
  unsigned int EBO;
  ShaderProgram shader_program;
  bool updated_buffer;
  int height;
  int width;
} Renderer;

Renderer renderer_create(WindowState *windowState, bool is3d);
void renderer_push_vert(Renderer *renderer, Vertex *vertices, int n_vertices,
                        int *indices, int n_indices);
void renderer_empty(Renderer *renderer);
void renderer_render(Renderer *renderer);
void renderer_flush(Renderer *renderer);
void renderer_prep(Renderer *renderer, FColor color);
#endif
