#ifndef SETTINGS_H
#define SETTINGS_H

#include <SDL3/SDL_events.h>
typedef struct {
  int window_width;
  int window_height;
  const char *program_name;
  void (*init)();
  void (*render)();
  void (*update)();
  void (*event)(SDL_Event event);
  void (*destroy)();
} EngineSettings;

#endif
