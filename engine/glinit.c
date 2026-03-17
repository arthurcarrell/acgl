#include "glinit.h"
#include "sdl.h"
#include "shader.h"
#include <glad/glad.h>
#include <stddef.h>

void glad_init() {
  if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
    SDL_destroy_err("Failed to initalise GLAD!");
  }
}

void opengl_init(WindowState state) {
  glad_init();
  glViewport(0, 0, state.width, state.height);
}
