#ifndef SHADER_PROGRAM_H
#define SHADER_PROGRAM_H

#include "matrix.h"
#include <stdbool.h>
typedef struct ShaderProgram {
  int id;
} ShaderProgram;

ShaderProgram shaderprogram_create(char *vertex_addr, char *fragment_addr);
void shaderprogram_use(ShaderProgram *shaderprogram);
void shaderprogram_set_int(ShaderProgram *shaderprogram, char *name, int a);
void shaderprogram_set_float(ShaderProgram *shaderprogram, char *name, float a);
void shaderprogram_set_mat4(ShaderProgram *shaderprogram, char *name, Mat4 *a);
#endif // !SHADER_PROGRAM_H
