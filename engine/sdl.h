#ifndef SDL_H
#define SDL_H
#include <SDL3/SDL_video.h>
#include <stdbool.h>

typedef struct {
  // pointers to SDL stuff
  SDL_Window *window;
  SDL_GLContext context;

  int width;
  int height;
  // control flow
  bool quit;
} WindowState;

extern WindowState windowState;

void SDL_init();
void SDL_destroy_err(char *err);
#endif // !SDL_H
