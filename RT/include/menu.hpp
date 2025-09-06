#pragma once

#include <string>
#include <vector>
#include "graphics.hpp"

#define FLAG_MENU_VISIBLE 0b00000001
#define FLAG_MENU_ITEM 0b00000010
#define FLAG_MENU_VERTICAL 0b00000100
#define FLAG_MENU_SELECTED 0b00001000

#define MENU_BG_COLOR 0xFFFFFF1F
#define MENU_FONT_COLOR 0x101010AF
#define MENU_BG_COLOR_CLICK 0x7F7F7F9F
#define MENU_FONT_COLOR_CLICK 0x0000FFCF
#define MENU_HORIZONTAL_PADDING 16
#define MENU_VERTICAL_PADDING 1

#define MENU_FILE "File"
#define MENU_HELP "Help"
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
	Uint8 flags;
	bool (*F)();
public:

	Menu(const std::string&, AppWindow*, SDL_Rect, TTF_Font*, Uint8, bool (*)() = NULL);
	~Menu();

	SDL_Texture* createTexture(TTF_Font*, RGBA&, RGBA&, SDL_Renderer*);
	void add(Menu*);
	bool draw(SDL_Renderer*);
	SDL_Rect* getRect();
	void visible(bool);
	bool checkFlag(Uint8);
	void togglingFlag(Uint8);
};
