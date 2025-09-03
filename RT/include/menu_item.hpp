#pragma once

#include <string>
#include <vector>
#include "SDL.h"
#include "SDL_ttf.h"

#define MI_BG_COLOR 0xfffffff0
#define MI_FONT_COLOR 0xffffffff
#define MI_PADDING_X 12
#define MI_PADDING_Y 6

class SubMenu;

class MenuItem
{
private:
	std::string title;
	TTF_Font* font = NULL;
	SDL_Rect rect;
	SDL_Surface* p_surface = NULL;
	SDL_Texture* p_texture = NULL;
	SubMenu* p_subMenu = NULL;
	bool open = false;
	bool (*F)() = NULL;
public:
	MenuItem(std::string, TTF_Font*, bool (*)() = NULL);
	~MenuItem();

	bool set_SubMenu(SubMenu*);
};
