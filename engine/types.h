#ifndef TYPES_H
#define TYPES_H
#include <endian.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
typedef struct {
  float x, y;
} Vec2;

typedef struct {
  float x, y, z;
} Vec3;

typedef struct {
  float x, y, z, w;
} Vec4;

typedef struct {
  uint8_t r, g, b, a;
} Color;

typedef struct {
  float r, g, b, a;
} FColor;

// default colors
static const Color COLOR_WHITE = (Color){255, 255, 255, 255};
static const Color COLOR_BLACK = (Color){0, 0, 0, 255};
static const Color COLOR_RED = (Color){255, 0, 0, 255};
static const Color COLOR_GREEN = (Color){0, 255, 0, 255};
static const Color COLOR_BLUE = (Color){0, 0, 255, 255};
static const Color COLOR_NONE = (Color){0, 0, 0, 0};

// Initalisers

// Returns an RGBA color, each color can be 0-255
static inline Color color(int r, int g, int b, int a) {
  return (Color){r, g, b, a};
}

// Returns an RGBA color, each color is 0.0-1.0
static inline FColor fcolor(float r, float g, float b, float a) {
  return (FColor){r, g, b, a};
}

static inline Vec2 vec2(float x, float y) { return (Vec2){x, y}; }
static inline Vec3 vec3(float x, float y, float z) { return (Vec3){x, y, z}; }
static inline Vec4 vec4(float x, float y, float z, float w) {
  return (Vec4){x, y, z, w};
}

// Vec2 maths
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
  const float epsilon = 1e-6f;
  return fabsf(a.x - b.x) < epsilon && fabsf(a.y - b.y) < epsilon;
}
static inline Vec2 vec2_sca(Vec2 a, float b) {
  return (Vec2){a.x * b, a.y * b};
}

// Vec3 maths
static inline Vec3 vec3_add(Vec3 a, Vec3 b) {
  return (Vec3){a.x + b.x, a.y + b.y, a.z + b.z};
}
static inline Vec3 vec3_sub(Vec3 a, Vec3 b) {
  return (Vec3){a.x - b.x, a.y - b.y, a.z - b.z};
}
static inline Vec3 vec3_mul(Vec3 a, Vec3 b) {
  return (Vec3){a.x * b.x, a.y * b.y, a.z * b.z};
}
static inline Vec3 vec3_div(Vec3 a, Vec3 b) {
  return (Vec3){a.x / b.x, a.y / b.y, a.z / b.z};
}
static inline bool vec3_cmp(Vec3 a, Vec3 b) {
  const float epsilon = 1e-6f;
  return fabsf(a.x - b.x) < epsilon && fabsf(a.y - b.y) < epsilon &&
         fabsf(a.z - b.z) < epsilon;
}
static inline Vec3 vec3_sca(Vec3 a, float b) {
  return (Vec3){a.x * b, a.y * b, a.z * b};
}
static inline Vec3 vec3_nor(Vec3 a) {
  float len_sq = a.x * a.x + a.y * a.y + a.z * a.z;
  if (len_sq < 1e-6f) {
    return (Vec3){0, 0, 0};
  }
  float len = sqrtf(len_sq);
  float inv = 1.0 / len;
  return (Vec3){a.x * inv, a.y * inv, a.z * inv};
}
// Converting Colors
static inline FColor color_to_fcolor(Color color) {
  return (FColor){color.r / 255.0, color.g / 255.0, color.b / 255.0,
                  color.a / 255.0};
}
static inline Color fcolor_to_color(FColor color) {
  return (Color){color.r * 255, color.g * 255, color.b * 255, color.a * 255};
}
#endif // ! TYPES_H
