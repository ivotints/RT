#pragma once

#include "SDL3/SDL.h"

class AppWindow;

void key_up_handler(AppWindow&, SDL_Event&);
void key_down_handler(AppWindow&, SDL_Event&);
void mouse_up_handler(AppWindow&, SDL_Event&);
void mouse_wheel(AppWindow&, SDL_Event&);
