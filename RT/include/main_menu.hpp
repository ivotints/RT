#pragma once

#include <string>
#include <vector>
#include "SDL.h"
// #include "sub_menu.hpp"
#include "app_window.hpp"

class SubMenu;

class MainMenu
{
private:
	std::vector<SubMenu*> menus;
	SDL_Rect rect;
	AppWindow* appWin;
	bool show = false;
public:
	MainMenu(AppWindow*);
	~MainMenu();

	bool draw();

	bool create();
};
