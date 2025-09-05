#pragma once
#include "SDL.h"
#include "menu.hpp"

#define WIDTH 1280
#define HEIGHT 720

// #define TTF "./assets/ubuntu.mono.ttf"
#define TTF "./assets/OpenSans_Condensed-SemiBold.ttf"
#define TTF_SIZE 16

class AppWindow
{
private:
	std::vector<Menu*> menu;
public:
	static bool running;
	const char* title;
	int w, h;
	SDL_WindowFlags flags;

	SDL_Window* p_window = NULL;
	SDL_Renderer* p_renderer = NULL;
	SDL_Texture* p_background = NULL;
	
	AppWindow(const char* = "RT", int = WIDTH, int = HEIGHT, SDL_WindowFlags = SDL_WINDOW_SHOWN);
	~AppWindow();

	bool init();
	bool initMenu();
	void drawMenu();
	void togglingMenu();
};
