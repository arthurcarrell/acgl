#include "shader_program.h"
#include "matrix.h"
#include "shader.h"
#include <stdio.h>

ShaderProgram shaderprogram_create(char *vertadr, char *fragadr) {
  ShaderProgram shaderprogram = (ShaderProgram){0};
  Shader vertex = shader_create(vertadr, GL_VERTEX_SHADER);
  Shader fragment = shader_create(fragadr, GL_FRAGMENT_SHADER);

  shaderprogram.id = glCreateProgram();
  glAttachShader(shaderprogram.id, vertex.id);
  glAttachShader(shaderprogram.id, fragment.id);
  glLinkProgram(shaderprogram.id);

  int success;
  glGetProgramiv(shaderprogram.id, GL_LINK_STATUS, &success);
  if (!success) {
    char info[512];
    glGetProgramInfoLog(shaderprogram.id, 512, NULL, info);
    fprintf(stderr, "Failed to link:\n%s\n", info);
  }

  shader_destroy(&vertex);
  shader_destroy(&fragment);

  return shaderprogram;
}

void shaderprogram_use(ShaderProgram *sp) { glUseProgram(sp->id); }

// uniform setters
void shaderprogram_set_float(ShaderProgram *shaderprogram, char *name,
                             float a) {
  glUniform1f(glGetUniformLocation(shaderprogram->id, name), a);
}
void shaderprogram_set_int(ShaderProgram *shaderprogram, char *name, int a) {
  glUniform1i(glGetUniformLocation(shaderprogram->id, name), a);
}

void shaderprogram_set_mat4(ShaderProgram *shaderprogram, char *name, Mat4 *a) {
  glad_glUniformMatrix4fv(glGetUniformLocation(shaderprogram->id, name), 1,
                          GL_TRUE, a->values);
}
