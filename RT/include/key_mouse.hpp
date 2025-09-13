#pragma once

#include "SDL3/SDL.h"

class AppWindow;

void key_handler(AppWindow&, SDL_Event&);
void mouse_handler(AppWindow&, SDL_Event&);