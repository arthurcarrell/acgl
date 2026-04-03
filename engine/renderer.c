// glad
#include "glad/glad.h"

#include "renderer.h"
#include "sdl.h"
#include "string.h"
#include "types.h"
#include "vertex.h"
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>

Renderer renderer_create(WindowState *windowState, bool is3d) {
  Renderer renderer = (Renderer){0};

  renderer.height = windowState->height;
  renderer.width = windowState->width;
  glGenBuffers(1, &renderer.VBO);
  glGenBuffers(1, &renderer.EBO);
  glGenVertexArrays(1, &renderer.VAO);
  glBindVertexArray(renderer.VAO);

  // copy vertices into opengl buffer
  glBindBuffer(GL_ARRAY_BUFFER, renderer.VBO);

  // position
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                        (void *)offsetof(Vertex, point));
  glEnableVertexAttribArray(0);

  // color
  glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                        (void *)offsetof(Vertex, color));
  glEnableVertexAttribArray(1);
  renderer.shader_program =
      shaderprogram_create("default.vert", "default.frag");

  // bind element buffer
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, renderer.EBO);
  if (is3d) {
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
  }

  return renderer;
}

void renderer_empty(Renderer *renderer) { renderer->n_vertices = 0; }

void renderer_prep(Renderer *renderer, FColor background) {
  glClearColor(background.r, background.g, background.b, background.a);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glUseProgram(renderer->shader_program.id);
}
void renderer_render(Renderer *renderer) {
  if (renderer->updated_buffer) {
    glBufferSubData(GL_ARRAY_BUFFER, 0, renderer->n_vertices * sizeof(Vertex),
                    renderer->buffer);
    glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0,
                    renderer->n_indices * sizeof(int), renderer->ind_buffer);
  } else {
    glBufferData(GL_ARRAY_BUFFER, renderer->n_vertices * sizeof(Vertex),
                 renderer->buffer, GL_DYNAMIC_DRAW);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, renderer->n_indices * sizeof(int),
                 renderer->ind_buffer, GL_DYNAMIC_DRAW);
  }
  glDrawElements(GL_TRIANGLES, renderer->n_indices, GL_UNSIGNED_INT, 0);
  renderer->updated_buffer = true;
}

void renderer_flush(Renderer *renderer) {
  renderer_render(renderer);
  renderer_empty(renderer);
}

void renderer_push_vert(Renderer *renderer, Vertex *vertices, int n_vertices,
                        int *indices, int n_indices) {
  if (renderer->n_indices + n_indices > RENDERER_MAX_INDICES ||
      renderer->n_vertices + n_vertices > RENDERER_MAX_VERTICES) {
    renderer_flush(renderer);
  }

  // copy indices into buffer
  memcpy(&renderer->ind_buffer[renderer->n_indices], indices,
         sizeof(int) * n_indices);
  renderer->n_indices += n_indices;

  // copy verticies into buffer
  memcpy(&renderer->buffer[renderer->n_vertices], vertices,
         sizeof(Vertex) * n_vertices);
  renderer->n_vertices += n_vertices;
}
