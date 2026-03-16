#include "../engine/sdl/sdl.h"
#include <SDL3/SDL_init.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
  SDL_init();
  printf("hello world!\n");
  SDL_Quit();
  return 0;
}
