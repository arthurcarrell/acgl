#ifndef VERTEX_H
#define VERTEX_H
#include "types.h"
typedef struct {
  Vec3 point;
  FColor color;
} Vertex;

static inline Vertex vertex(Vec3 point, FColor color) {
  return (Vertex){point, color};
}

#endif
