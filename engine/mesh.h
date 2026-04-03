#ifndef MESH_H
#define MESH_H

#include "vertex.h"

// not a triangle or a square? its a mesh, triangles and squares are
// simplified meshes too.
typedef struct {
  Vertex *vertices;
  int *indices;
  int n_vertices;
  int n_indices;
} Mesh;

Mesh mesh_create_vi(Vertex *vertices, int n_vertices, int *indices,
                    int n_indices);
void mesh_calc_ind(Mesh *mesh);
#endif // !MESH_H
