#pragma once

#include "SDL3/SDL.h"
#include "SDL3_ttf/SDL_ttf.h"
#include "SDL3_image/SDL_image.h"

// #define WIDTH 640
// #define HEIGHT 360
#define WIDTH 1280
#define HEIGHT 720
// #define WIDTH 1000
// #define HEIGHT 1000

// #define TTF "./RT/assets/ubuntu.mono.ttf"
// #define TTF "./RT/assets/OpenSans_Condensed-SemiBold.ttf"
#define TTF "./assets/OpenSans_Condensed-ExtraBold.ttf"
#define TTF_SIZE 16

// #define BACKGROUND_IMG "./assets/_bg_2.png"
#define BACKGROUND_IMG "./assets/black.png"
#define BACKGROUND_COLOR 0x000000FF

// #define RGB_R 0
// #define RGB_G 1
// #define RGB_B 2

// struct alignas(16) RGB8
// {
// 	union {
// 		Uint8 rgb_m3[3];
// 		struct { Uint8 r, g, b; };
// 	};

// 	RGB8() : r(0), g(0), b(0) {}
// 	RGB8(float _r, float _g, float _b)
// 		: r(_r), g(_g), b(_b) {}
// };

// #define RGBA_R 0
// #define RGBA_G 8
// #define RGBA_B 16
// #define RGBA_A 24

// struct alignas(16) RGBA8
// {
// 	union {
// 		struct { Uint8 a, b, g, r; };
// 		Uint32 rgba;
// 	};

// 	RGBA8() : a(1.f), b(0.f), g(0.f), r(0.f) {}
// 	RGBA8(float _r, float _g, float _b, float _a = 1.0f)
// 		: a(_a), b(_b), g(_g), r(_r) {}
// };
