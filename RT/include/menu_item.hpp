#pragma once

#include <string>
#include <vector>
#include "SDL.h"
#include "SDL_ttf.h"
// #include "sub_menu.hpp"

class MenuItem
{
private:
	std::string title;
	SDL_Rect rect;
	void* p_subMenu = NULL;
	bool open = false;
	bool (*F)() = NULL;
public:
	MenuItem(std::string, bool (*)());
	~MenuItem();

	bool set_SubMenu(void*);
};
