#pragma once

#include <string>
#include <vector>
#include "SDL.h"
#include "SDL_ttf.h"

#define M_BG_COLOR 0xfffffff0
#define M_FONT_COLOR 0xffffffff
#define M_PADDING_X 12
#define M_PADDING_Y 6

#define M_FILE "File"
#define M_HELP "Help"
#define MF_OPEN "Open"
#define MF_SAVE "Save"
#define MF_EXIT "Exit"
#define MH_VERSION "Version"
#define MH_ABOUT "About"


class SubMenu;
class AppWindow;

class MainMenu
{
private:
public:
	std::vector<SubMenu*> menus;
	TTF_Font* font = NULL;
	SDL_Rect rect;
	SDL_Surface* p_surface = NULL;
	SDL_Texture* p_texture = NULL;
	AppWindow* p_appWin = NULL;
	bool show = true;

	MainMenu();
	~MainMenu();

	bool draw();

	bool create(AppWindow*);
};
