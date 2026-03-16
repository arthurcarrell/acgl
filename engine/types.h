#ifndef TYPES_H
#define TYPES_H
#include <stdbool.h>
#include <stdint.h>
typedef struct {
  float x, y;
} Vec2;

typedef struct {
  float x, y, z;
} Vec3;

typedef struct {
  uint8_t r, g, b, a;
} Color;

// default colors
static const Color COLOR_WHITE = (Color){255, 255, 255, 255};
static const Color COLOR_BLACK = (Color){0, 0, 0, 255};
static const Color COLOR_RED = (Color){255, 0, 0, 255};
static const Color COLOR_GREEN = (Color){0, 255, 0, 255};
static const Color COLOR_BLUE = (Color){0, 0, 255, 255};
static const Color COLOR_NONE = (Color){0, 0, 0, 0};

static inline Vec2 vec2_add(Vec2 a, Vec2 b) {
  return (Vec2){a.x + b.x, a.y + b.y};
}
static inline Vec2 vec2_sub(Vec2 a, Vec2 b) {
  return (Vec2){a.x - b.x, a.y - b.y};
}
static inline Vec2 vec2_mul(Vec2 a, Vec2 b) {
  return (Vec2){a.x * b.x, a.y * b.y};
}
static inline Vec2 vec2_div(Vec2 a, Vec2 b) {
  return (Vec2){a.x / b.x, a.y / b.y};
}
static inline bool vec2_cmp(Vec2 a, Vec2 b) {
  return (a.x == b.x && a.y == b.y);
}

#endif // ! TYPES_H
