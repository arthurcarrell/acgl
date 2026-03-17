// glad
#include <glad/glad.h>

#include "shader.h"
#include <SDL3/SDL_filesystem.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool shader_load(Shader *shader, GLenum type) {
  shader->id = glCreateShader(type);
  glShaderSource(shader->id, 1, (char const *const *)&shader->src, NULL);
  glCompileShader(shader->id);

  // check for errors
  int success;
  glGetShaderiv(shader->id, GL_COMPILE_STATUS, &success);
  if (!success) {
    char info[200];
    glGetShaderInfoLog(shader->id, 200, NULL, info);
    printf("Failed to compile shader:\n%s\n", info);
  }
  return true;
}

bool shader_putsrc(Shader *shader, char *addr) {
  // create the path
  char *path =
      malloc((strlen(addr) + strlen("engine/shaders/") + 1) * sizeof(char));
  sprintf(path, "engine/shaders/%s", addr);

  FILE *fptr = fopen(path, "r");
  if (fptr == NULL) {
    fprintf(stderr, "Failed to open shader!\n");
    return false;
  }

  // free path
  free(path);

  // move pointer to the end of the file
  fseek(fptr, 0, SEEK_END);

  // get pointer pos
  int ptrpos = ftell(fptr);

  // move pointer back to the start of the file
  fseek(fptr, 0, SEEK_SET);

  // ptrpos is the amount of characters in the file
  // combined with sizeof the exact size of the file can be malloced
  // string terminator not included in count, so add 1
  char *buf = malloc((ptrpos + 1) * sizeof(char));

  // check that malloc was successful
  if (buf == NULL) {
    fprintf(stderr, "Failed to allocate buffer!\n");
  }

  fread(buf, 1, ptrpos, fptr);
  buf[ptrpos] = '\0';

  // close file pointer
  fclose(fptr);

  // copy data of string into shader source
  shader->src = malloc((ptrpos + 1) * sizeof(char));
  strcpy(shader->src, buf);
  shader->srclen = ptrpos;

  // free buffer
  free(buf);

  return true;
}

Shader shader_create(char *addr, GLenum type) {
  Shader shader = (Shader){0};
  shader_putsrc(&shader, addr);
  shader_load(&shader, type);
  return shader;
}

void shader_destroy(Shader *shader) {
  glDeleteShader(shader->id);
  free(shader->src);
  shader->id = 0;
  shader->srclen = 0;
  shader->src = NULL;
}
