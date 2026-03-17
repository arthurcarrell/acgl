#ifndef SHADER_H
#define SHADER_H
#include <glad/glad.h>
#include <stdbool.h>
typedef struct Shader {
  unsigned int id;
  char *src;
  int srclen;
} Shader;

/* Creates a shader with an ID and address based on the shader source given.
 * Returns a pointer to a Shader if successful.
 * Returns NULL if creating a Shader failed.*/
Shader shader_create(char *addr, GLenum type);

/* Loads and compiles the shader.
 * Returns true if successful.
 * Returns false if failure.
 *  NOTE: Automatically called during shader_create */
bool shader_load(Shader *shader, GLenum type);

/*Destroys the shader*/
void shader_destroy(Shader *shader);
#endif
