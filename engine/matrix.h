#ifndef MATRIX_H
#define MATRIX_H
#include "types.h"
#include <math.h>
#include <string.h>

/*
 * There's quite a lot here...
 * Warning! Unlike OpenGL, Matrices are Row-Major. (In OpenGL they are
 * Column-Major) For multiplying matrices together, it should be ordered:
 * Scale -> Rotation -> Translation
 * This is the opposite of what you'd see in an OpenGL tutorial.
 * This system is designed to replace OpenGL matrices, but because its
 * row-major, when uploading them to the GPU, make sure to tell OpenGL to
 * transpose!
 * INFO: Tell OpenGL to transpose when uploading matrix!
 */

typedef struct {
  float values[4 * 4];
} Mat4;

static inline Mat4 mat4(const float *values) {
  Mat4 mat = (Mat4){0};
  memcpy(mat.values, values, sizeof(float) * 16);
  return mat;
}

// Simple operations

static inline Mat4 mat4_add(Mat4 a, Mat4 b) {
  Mat4 res;
  for (int i = 0; i < 16; i++) {
    res.values[i] = a.values[i] + b.values[i];
  }
  return res;
}
static inline Mat4 mat4_sub(Mat4 a, Mat4 b) {
  Mat4 res;
  for (int i = 0; i < 16; i++) {
    res.values[i] = a.values[i] - b.values[i];
  }
  return res;
}
static inline Mat4 mat4_scalar(Mat4 a, const float b) {
  Mat4 res;
  for (int i = 0; i < 16; i++) {
    res.values[i] = a.values[i] * b;
  }
  return res;
}

// Multiplication !Complex!
static inline Mat4 mat4_mul(Mat4 a, Mat4 b) {
  Mat4 res = {0};
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++) {
      float num = 0;
      for (int i = 0; i < 4; i++) {
        num += (a.values[(r * 4) + i] * b.values[(i * 4) + c]);
      }
      res.values[r * 4 + c] = num;
    }
  }

  return res;
}

static inline Mat4 mat4_identity(float v) {
  return (Mat4){v, 0, 0, 0, 0, v, 0, 0, 0, 0, v, 0, 0, 0, 0, 1};
}

// -- VECTORS AND MATRIXES --

static inline Vec4 vec4_mulmat4(Vec4 v, Mat4 m) {
  Vec4 res;
  res.x = m.values[0] * v.x + m.values[1] * v.y + m.values[2] * v.z +
          m.values[3] * v.w;

  res.y = m.values[4] * v.x + m.values[5] * v.y + m.values[6] * v.z +
          m.values[7] * v.w;

  res.z = m.values[8] * v.x + m.values[9] * v.y + m.values[10] * v.z +
          m.values[11] * v.w;

  res.w = m.values[12] * v.x + m.values[13] * v.y + m.values[14] * v.z +
          m.values[15] * v.w;

  return res;
}

// Create a Matrix for scaling with the vector. Bad by itself, combine it with
// other matrix transformations.
static inline Mat4 mat4_scale(Vec3 scalar) {
  Mat4 mat = mat4_identity(1);
  mat.values[0] = scalar.x;
  mat.values[5] = scalar.y;
  mat.values[10] = scalar.z;
  mat.values[15] = 1;
  return mat;
}

static inline Mat4 mat4_translate(Vec3 transvec) {
  Mat4 mat = mat4_identity(1);
  mat.values[3] = transvec.x;
  mat.values[7] = transvec.y;
  mat.values[11] = transvec.z;
  return mat;
}

static inline Mat4 mat4_rotate(Vec3 rotvec, float theta) {
  Mat4 mat = mat4_identity(1);
  float c = cosf(theta);
  float s = sinf(theta);
  float t = 1.0 - c;

  Vec3 vecnor = vec3_nor(rotvec);
  float x = vecnor.x;
  float y = vecnor.y;
  float z = vecnor.z;

  mat.values[0] = c + x * x * t;
  mat.values[1] = x * y * t - z * s;
  mat.values[2] = x * z * t + y * s;
  mat.values[4] = y * x * t + z * s;
  mat.values[5] = c + y * y * t;
  mat.values[6] = y * z * t - x * s;
  mat.values[8] = z * x * t - y * s;
  mat.values[9] = z * y * t + x * s;
  mat.values[10] = c + z * z * t;

  return mat;
}

static inline Mat4 mat4_ortho(float l, float r, float b, float t, float n,
                              float f) {
  Mat4 mat = mat4_identity(1);
  mat.values[0] = 2.0 / (r - l);
  mat.values[5] = 2.0 / (t - b);
  mat.values[10] = -2.0 / (f - n);

  // translate
  mat.values[3] = -(r + l) / (r - l);
  mat.values[7] = -(t + b) / (t - b);
  mat.values[11] = -(f + n) / (f - n);
  return mat;
}

#endif // !MATRIX_H
