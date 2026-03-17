// glad
#include <glad/glad.h>

#include "engine_main.h"
#include "glinit.h"
#include "settings.h"
#include <SDL3/SDL_events.h>

void init() {}

void render() {
  glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT);
  glUseProgram(GL.shader_program);
  glBindVertexArray(GL.VAO);
  glDrawArrays(GL_TRIANGLES, 0, 3);
}

void update() {}
void event(SDL_Event event) {}
void destroy() {}

int main(int argc, char *argv[]) {
  EngineSettings settings = (EngineSettings){.window_width = 800,
                                             .window_height = 600,
                                             .program_name = "my program",
                                             .init = init,
                                             .render = render,
                                             .update = update,
                                             .event = event,
                                             .destroy = destroy};
  return engine_main(&settings);
}
