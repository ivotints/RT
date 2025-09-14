#pragma once
#include "graphics.hpp"
#include "app_window.hpp"
#include "main_menu.hpp"

class AppWindow
{
private:
	const char* title;
	int w, h;
	Uint32 flags;
public:
	static bool running;

	SDL_Window* p_window = nullptr;
	SDL_Renderer* p_renderer = nullptr;
	SDL_Texture* p_background = nullptr;
	MainMenu* p_main_menu = nullptr;
	
	AppWindow(const char* = "RT", int = WIDTH, int = HEIGHT, Uint32 = SDL_WINDOW_RESIZABLE );
	~AppWindow();

	bool init();
	void quit();
};
