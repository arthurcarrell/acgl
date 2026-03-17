#ifndef GLINIT_H
#include "sdl.h"

typedef struct GLState {
  unsigned int shader_program;
  unsigned int VBO;
  unsigned int VAO;
} GLState;

extern GLState GL;
void opengl_init(WindowState state);
#endif // !GLINIT_H
