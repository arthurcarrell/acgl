#include "mesh.h"
#include "renderer.h"
#include "vertex.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

Mesh mesh_create_vi(Vertex *vertices, int n_vertices, int *indices,
                    int n_indices) {
  return (Mesh){vertices, indices, n_vertices, n_indices};
}

void mesh_upload(Renderer *renderer, Mesh *mesh) {
  renderer_push_vert(renderer, mesh->vertices, mesh->n_vertices, mesh->indices,
                     mesh->n_indices);
}

enum OBJtoken { NEWLINE, VERTEX };

Mesh mesh_from_obj(FILE *fptr, size_t length) {
  char *line = NULL;
  size_t line_len;
  ssize_t n_read;

  while ((n_read = getline(&line, &line_len, fptr)) != -1) {
    // break down the line for each space
    char *token = strtok(line, " ");
    while (token != NULL) {
      if (token[0] == '#') {
        break; // this is a comment, so just go to the next line
      }
    }
  }
}
