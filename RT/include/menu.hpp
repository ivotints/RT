#pragma once

#include <string>
#include <vector>
#include "SDL.h"
#include "SDL_ttf.h"

#define FLAG_MENU_SHOW 0b00000001
#define FLAG_MENU_ITEM 0b00000010
#define FLAG_MENU_VERTICAL 0b00000100

#define MENU_BG_COLOR 0x7F7F7F7F
#define MENU_FONT_COLOR 0xFFFFFFFF
#define MENU_BG_COLOR_CLICK 0x7F7F7FBF
#define MENU_FONT_COLOR_CLICK 0x0000FFFF
#define MENU_HORIZONTAL_PADDING 12
#define MENU_VERTICAL_PADDING_Y 6

#define MENU_FILE "File"
#define MEMU_HELP "Help"
#define MENU_FILE_OPEN "Open"
#define MENU_FILE_SAVE "Save"
#define MENU_FILE_EXIT "Exit"
#define MENU_HELP_VERSION "Version"
#define MENU_HELP_ABOUT "About"

class AppWindow;

class Menu
{
private:
	const std::string title;
	std::vector<Menu*> menu;
	SDL_Rect rect;
	SDL_Texture* p_texture = NULL;
	SDL_Texture* p_texture_click = NULL;
	// AppWindow* p_appWin = NULL;
	char flags;
	bool (*F)();
public:

	Menu(const std::string&, AppWindow*, SDL_Rect, TTF_Font*, char, bool (*)() = NULL);
	~Menu();

	void add(Menu*);
	bool draw();
	SDL_Texture* getTexture();
	SDL_Rect* getRect();
	void togglingFlag(char);
};
