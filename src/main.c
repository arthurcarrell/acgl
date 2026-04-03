// glad
#include <SDL3/SDL_keycode.h>
#include <glad/glad.h>

#include "engine_main.h"
#include "matrix.h"
#include "quad.h"
#include "renderer.h"
#include "settings.h"
#include "shader_program.h"
#include "triangle.h"
#include "types.h"
#include "vertex.h"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_timer.h>
#include <stdbool.h>
#include <stdio.h>

#define PI 3.1415926

struct state {
  bool is_wireframe;
} state;

void init(Renderer *renderer) {
  state.is_wireframe = false;

  Quad quad = quad_create_v(
      (Vertex[]){vertex(vec3(1, 1, 0), color_to_fcolor(COLOR_RED)),
                 vertex(vec3(1, -1, 0), color_to_fcolor(COLOR_BLUE)),
                 vertex(vec3(-1, -1, 0), color_to_fcolor(COLOR_GREEN)),
                 vertex(vec3(-1, 1, 0), fcolor(1, 1, 0, 1))});

  quad_upload(renderer, &quad);
}

void render(Renderer *renderer) {
  // Clear the screen
  renderer_prep(renderer, fcolor(0.2f, 0.3f, 0.3f, 1.0f));
  // Rendering code

  // Orthographic matrix
  float aspect = (float)renderer->width / (float)renderer->height;
  Mat4 proj = mat4_ortho(-aspect, aspect, -1.0, 1.0, -1.0, 1.0);

  // create the matrix to apply to the shader
  float rot = SDL_GetTicks() / 1000.0;
  Mat4 rotate = mat4_rotate(vec3(1, 1, 0), rot);
  Mat4 scale = mat4_scale(vec3(0.5f, 0.5f, 1));

  Mat4 model = mat4_mul(proj, mat4_mul(mat4_translate(vec3(-0.5, 0, 0)),
                                       mat4_mul(rotate, scale)));
  Mat4 base = mat4_mul(proj, scale);

  // apply it
  shaderprogram_set_mat4(&renderer->shader_program, "u_mat", &model);

  // Tell the renderer to present
  renderer_render(renderer);
}

void update() {}
void event(SDL_Event *event) {
  if (event->type == SDL_EVENT_KEY_DOWN && event->key.key == SDLK_W) {
    if (state.is_wireframe) {
      glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
      state.is_wireframe = false;
    } else {
      glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
      state.is_wireframe = true;
    }
  }
}
void destroy() {}

int main(int argc, char *argv[]) {
  EngineSettings settings = (EngineSettings){.window_width = 1000,
                                             .window_height = 600,
                                             .program_name = "my program",
                                             .is3d = true,
                                             .init = init,
                                             .render = render,
                                             .update = update,
                                             .event = event,
                                             .destroy = destroy};
  return engine_main(&settings);
}
