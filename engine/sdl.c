#include "sdl.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_video.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

WindowState windowState = (WindowState){0};

void SDL_destroy() {
  SDL_Quit();
  exit(1);
}

void SDL_destroy_err(char *msg) {
  fprintf(stderr, "%s\nError:\n%s", msg, SDL_GetError());
  SDL_destroy();
}

void SDL_init() {
  windowState.quit = false;

  if (!SDL_Init(SDL_INIT_VIDEO)) {
    // sdl failed to initate
    SDL_destroy_err("Failed to initalise SDL_VIDEO");
  }

  // set target OpenGL version - in this case 3.3 (330)
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
  // enable double buffering
  SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
  SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

  windowState.window = SDL_CreateWindow("test", windowState.width,
                                        windowState.height, SDL_WINDOW_OPENGL);
  if (!windowState.window) {
    SDL_destroy_err("Failed to create window");
  }

  windowState.context = SDL_GL_CreateContext(windowState.window);
  SDL_GL_SetSwapInterval(1);
  // OpenGL commands required, prob put in "opengl.c" function
}
