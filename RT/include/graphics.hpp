#pragma once

#include "SDL.h"
#include "SDL_ttf.h"
#include "SDL_image.h"
#include "app_window.hpp"

#define BACKGROUND_IMG "./assets/_bg_2.png"
#define BACKGROUND_COLOR 0x7F7F7FFF

union RGBA
{
	Uint8 ABGR_4[4];
	int RGBA;
};
