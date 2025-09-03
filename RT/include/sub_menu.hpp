#pragma once

#include <string>
#include <vector>
#include "SDL.h"
#include "SDL_ttf.h"
#include "menu_item.hpp"

class SubMenu
{
private:
	std::string title;
	TTF_Font* font = NULL;
	SDL_Rect rect;
	SDL_Surface* p_surface = NULL;
	SDL_Texture* p_texture = NULL;
	std::vector<SDL_Rect> rects;
	std::vector<MenuItem*> items;
	bool show = false;
	bool main = false;
public:
	SubMenu(std::string, TTF_Font*, bool = false);
	~SubMenu();

	bool draw();
	bool addItem(MenuItem*);
};
