#include "engine_main.h"
#include "glinit.h"
#include "renderer.h"
#include "sdl.h"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <stdbool.h>
int engine_main(EngineSettings *settings) {
  windowState.height = settings->window_height;
  windowState.width = settings->window_width;
  SDL_init();
  opengl_init(windowState);
  Renderer renderer = renderer_create(&windowState, true);

  // program init
  settings->init(&renderer);

  while (!windowState.quit) {
    // handle events
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      switch (event.type) {
      case SDL_EVENT_QUIT:
        // quit the program
        windowState.quit = true;
        break;
      default:
        // its another event, send it to the user
        settings->event(&event);
        break;
      }
    }

    // update
    settings->update();
    // render
    settings->render(&renderer);

    // actually display the window
    SDL_GL_SwapWindow(windowState.window);
  }

  // program destroy
  settings->destroy();
  SDL_Quit();
  return 0;
}
