#pragma once

#include <string>
#include <vector>
#include "SDL.h"
#include "menu_item.hpp"

class SubMenu
{
private:
	std::string title;
	SDL_Rect rect;
	std::vector<SDL_Rect> rects;
	std::vector<MenuItem*> items;
	bool open = false;
	bool main = false;
public:
	SubMenu(std::string, bool);
	~SubMenu();

	bool draw();
	bool addItem(MenuItem*);
};
