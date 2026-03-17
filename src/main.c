// glad
#include <glad/glad.h>

#include "engine_main.h"
#include "matrix.h"
#include "renderer.h"
#include "settings.h"
#include "shader_program.h"
#include "triangle.h"
#include "types.h"
#include "vertex.h"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_timer.h>
#include <stdio.h>

void init(Renderer *renderer) {
  Vec3 points[] = {vec3(-1.0, -1.0, 1.0), vec3(1.0, -1.0, 1.0),
                   vec3(0.0, 1.0, 1.0)};
  FColor colors[] = {fcolor(1.0, 0.0, 0.0, 1.0), fcolor(0.0, 1.0, 0.0, 1.0),
                     fcolor(0.0, 0.0, 1.0, 1.0)};

  Vertex trianglevert[] = {
      vertex(vec3(-0.5, -0.5, 1.0), color_to_fcolor(COLOR_BLUE)),
      vertex(vec3(0.5, -0.5, 1.0), color_to_fcolor(COLOR_GREEN)),
      vertex(vec3(0, 0.5, 1.0), color_to_fcolor(COLOR_RED))};

  // vertex

  Triangle tri = triangle_create_pc(points, colors);
  triangle_upload(&tri, renderer);

  Triangle tri2 = triangle_create_v(trianglevert);
  triangle_upload(&tri2, renderer);

  // MATRIX TEST
  Vec4 testvec = vec4(1, 2, 3, 4);
  printf("vec4 with indentity matrix:\n");
  Vec4 res = vec4_mulmat4(testvec, mat4_identity(2));
  printf("x:%f y:%f z:%f w:%f\n", res.x, res.y, res.z, res.w);
}

void render(Renderer *renderer) {
  // Clear the screen
  glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT);
  glUseProgram(renderer->shader_program.id);

  // Rendering code here
  Mat4 model = mat4_mul(mat4_translate(vec3(-0.5f, 0.0f, 0.0f)),
                        mat4_scale(vec3(1.0f, 1.0f, 1.0f)));
  shaderprogram_set_mat4(&renderer->shader_program, "u_mat", &model);

  // Tell the renderer to present
  renderer_render(renderer);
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
