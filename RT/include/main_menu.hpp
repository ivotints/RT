#pragma once

#include <vector>
#include "menu.hpp"

class MainMenu
{
private:
	Menu menu;
	AppWindow* p_appWin = nullptr;
public:
	MainMenu();
	~MainMenu();

	bool init(AppWindow*);
	bool initFile(SDL_Renderer*, SDL_FRect&, TTF_Font*);
	bool initSettings(SDL_Renderer*, SDL_FRect&, TTF_Font*);
	bool initHelp(SDL_Renderer*, SDL_FRect&, TTF_Font*);

	void draw();
	void hide();
	bool isVisible();
	void click(SDL_FPoint*);
	void toggling();
	void reset();
};
