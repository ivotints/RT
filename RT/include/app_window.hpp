#pragma once
#include "graphics.hpp"
#include "app_window.hpp"
#include "main_menu.hpp"

class AppWindow
{
private:
public:
	static bool running;
	const char* title;
	int w, h;
	Uint32 flags;

	SDL_Window* p_window = nullptr;
	SDL_Renderer* p_renderer = nullptr;
	SDL_Texture* p_background = nullptr;
	MainMenu* p_main_menu = nullptr;
	
	AppWindow(const char* = "RT", int = WIDTH, int = HEIGHT, Uint32 = SDL_WINDOW_RESIZABLE );
	~AppWindow();

	bool init();
	void quit();
};
