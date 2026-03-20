#pragma once

#include <string>
#include <vector>
#include "graphics.hpp"
#include "color.hpp"

#define FLAG_MENU_VISIBLE		0b00000001
#define FLAG_MENU_ITEM			0b00000010
#define FLAG_MENU_MAIN			0b00000100
#define FLAG_MENU_SELECTED		0b00001000
#define FLAG_MENU_HORIZONTAL	0b00010000

#define MENU_BG_COLOR 0xFFFFFF1F
#define MENU_FONT_COLOR 0x505050AF
#define MENU_BG_COLOR_CLICK 0x7F7F7F9F
#define MENU_FONT_COLOR_CLICK 0x0000FFCF
#define MENU_HORIZONTAL_PADDING 16
#define MENU_VERTICAL_PADDING 1

#define MENU_FILE "File"
#define MENU_SETTTINGS "Settings"
#define MENU_HELP "Help"
#define MENU_FILE_OPEN "Open"
#define MENU_FILE_SAVE "Save"
#define MENU_FILE_EXIT "Exit"
#define MENU_SETTTINGS_WINDOW "Settings123"
#define MENU_HELP_VERSION "Version"
#define MENU_HELP_ABOUT "About"

class AppWindow;

class Menu
{
private:
	Menu* p_parent = nullptr;
	const std::string title;
	std::vector<Menu*> menu;
	SDL_Renderer* p_renderer = nullptr;
	SDL_FRect frect;
	SDL_Texture* p_texture = nullptr;
	SDL_Texture* p_texture_select = nullptr;
	
	SDL_FRect text_frect;
	SDL_Texture* p_texture_text = nullptr;
	SDL_Texture* p_texture_select_text = nullptr;
	
	Uint8 flags;
	bool (*F)(void*);
	void* ptrFArg = nullptr;
public:

	Menu();
	Menu(Menu*, const std::string&, SDL_Renderer*, SDL_FRect, TTF_Font*, Uint8, bool (*)(void*) = nullptr, void* = nullptr);
	virtual ~Menu();

	SDL_Texture* createTextTexture(TTF_Font*, Color&);
	SDL_Texture* createTexture(SDL_Texture*, Color&);
	bool createTextures();

	void add(Menu*);
	bool draw();
	bool hide();
	void drawSubmenu();
	void hideSubmenu();
	SDL_FRect* getFRectPtr();
	void setMaxW();
	
	bool click(SDL_FPoint*);
	bool checkF();

	void visible(bool);
	bool isVisible();
	
	void setFlag(Uint8);
	void unsetFlag(Uint8);
	bool checkFlag(Uint8);
	void togglingFlag(Uint8);

	void select();
	void unselect();
	Menu* getSelectedSubmenu();
	bool isSelected();
	void reset();
};
