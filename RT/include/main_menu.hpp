#pragma once

#include <vector>
#include "menu.hpp"

class MainMenu
{
private:
	Menu menu;
	AppWindow* p_appWin = nullptr;
	bool visible = true;
public:
	MainMenu();
	~MainMenu();

	bool init(AppWindow*);
	bool initFile(SDL_Renderer*, SDL_Rect&, TTF_Font*);
	bool initSettings(SDL_Renderer*, SDL_Rect&, TTF_Font*);
	bool initHelp(SDL_Renderer*, SDL_Rect&, TTF_Font*);

	void draw();
	bool isVisible();
	void click(SDL_Point*);
	void toggling();
};
