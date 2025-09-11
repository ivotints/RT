#pragma once

#include "SDL.h"
#include "SDL_ttf.h"
#include "SDL_image.h"

#define WIDTH 1280
#define HEIGHT 720

// #define TTF "./assets/ubuntu.mono.ttf"
// #define TTF "./assets/OpenSans_Condensed-SemiBold.ttf"
#define TTF "./assets/OpenSans_Condensed-ExtraBold.ttf"
#define TTF_SIZE 16

#define BACKGROUND_IMG "./assets/_bg_2.png"
#define BACKGROUND_COLOR 0x7F7F7FFF

#define R 3
#define G 2
#define B 1
#define A 0

union RGBA
{
	Uint8 ABGR_4[4];
	struct
	{
		Uint8 a;
		Uint8 r;
		Uint8 g;
		Uint8 b;
	} ;
	Uint32 RGBA;
};
