#pragma once
#include "SDL.h"
#include "menu.hpp"

#define WIDTH 1280
#define HEIGHT 720

class AppWindow
{
private:
public:
	static bool running;
	const char* title;
	int w, h;
	SDL_WindowFlags flags;

	// Pointers to our window and surface
	// SDL_Surface* p_winSurface = NULL;
	SDL_Window* p_window = NULL;
	SDL_Renderer* p_renderer = NULL;
	SDL_Texture* p_background = NULL;

	Menu* p_mainMenu = NULL;

	AppWindow(const char* = "RT", int = WIDTH, int = HEIGHT, SDL_WindowFlags = SDL_WINDOW_SHOWN);
	~AppWindow();

	bool init();
	bool initMenu();
};
