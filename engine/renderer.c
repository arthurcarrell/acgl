// glad
#include "glad/glad.h"

#include "renderer.h"
#include "string.h"
#include "vertex.h"
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>

Renderer renderer_create() {
  Renderer renderer = (Renderer){0};
  glGenBuffers(1, &renderer.VBO);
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

  return renderer;
}

void renderer_empty(Renderer *renderer) { renderer->n_vertices = 0; }

void renderer_render(Renderer *renderer) {
  if (renderer->updated_buffer) {
    glBufferSubData(GL_ARRAY_BUFFER, 0, renderer->n_vertices * sizeof(Vertex),
                    renderer->buffer);
  } else {
    glBufferData(GL_ARRAY_BUFFER, renderer->n_vertices * sizeof(Vertex),
                 renderer->buffer, GL_DYNAMIC_DRAW);
  }
  glDrawArrays(GL_TRIANGLES, 0, renderer->n_vertices);
  renderer->updated_buffer = true;
}

void renderer_flush(Renderer *renderer) {
  renderer_render(renderer);
  renderer_empty(renderer);
}

void renderer_push_vert(Renderer *renderer, Vertex *verticies, int n_vertices) {
  if (renderer->n_vertices + n_vertices > RENDERER_MAX_VERTICES) {
    renderer_flush(renderer);
  }
  memcpy(&renderer->buffer[renderer->n_vertices], verticies,
         sizeof(Vertex) * n_vertices);
  renderer->n_vertices += n_vertices;
}
