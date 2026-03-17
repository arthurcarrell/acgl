#include "glinit.h"
#include "sdl.h"
#include "shader.h"
#include <glad/glad.h>

GLState GL;
void glad_init() {
  if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
    SDL_destroy_err("Failed to initalise GLAD!");
  }
}

void opengl_init(WindowState state) {
  glad_init();

  glViewport(0, 0, state.width, state.height);
  // triangle

  // vertex buffer object
  glGenBuffers(1, &GL.VBO);

  Shader vertex = shader_create("default.vert", GL_VERTEX_SHADER);
  Shader fragment = shader_create("default.frag", GL_FRAGMENT_SHADER);

  GL.shader_program = glCreateProgram();
  glAttachShader(GL.shader_program, vertex.id);
  glAttachShader(GL.shader_program, fragment.id);
  glLinkProgram(GL.shader_program);

  shader_destroy(&vertex);
  shader_destroy(&fragment);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  // initate VAO
  glGenVertexArrays(1, &GL.VAO);
  // bind VAO
  glBindVertexArray(GL.VAO);

  // -- TRIANGLE --
  // thank you clang for ruining my formatted triangle - this looks like a mess
  // Basically its a triangle that has 2 of its points at the left and right
  // bottom and 1 at the center.
  // Most programs have (0,0) as the top left corner; in OpenGL (0,0) is the
  // center middle.
  float vertices[] = {-1.0f, -1.0f,     0.0f,      /* COLORS */ 1.0f,
                      0.0f,  0.0f,      1.0f,      -1.0f,
                      0.0f,  /**/ 0.0f, 1.0f,      0.0f,
                      0.0f,  1.0f,      0.0f /**/, 0.0f,
                      0.0f,  1.0f};
  // copy vertices into opengl buffer
  glBindBuffer(GL_ARRAY_BUFFER, GL.VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  // position
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  // color
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),
                        (void *)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);
}
