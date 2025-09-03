#pragma once
#include "SDL.h"

#define WIDTH 1280
#define HEIGHT 720

class AppWindow
{
private:
public:
	const char* title;
	int w, h;
	SDL_WindowFlags flags;

	// Pointers to our window and surface
	SDL_Surface* winSurface;
	SDL_Window* window;

	AppWindow(const char* = "RT", int = WIDTH, int = HEIGHT, SDL_WindowFlags = SDL_WINDOW_SHOWN);
	~AppWindow();

	bool init();
};
