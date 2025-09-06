#include "main_menu.hpp"
#include "SDL_ttf.h"
#include "logger.hpp"
#include "graphics.hpp"
#include "app_window.hpp"
#include "menu.hpp"
#include "menu_f.hpp"

MainMenu::MainMenu() {}

MainMenu::~MainMenu() {
}

bool MainMenu::init(AppWindow* _p_appWin) {
	this->p_appWin = _p_appWin;
	TTF_Font* p_font = TTF_OpenFont(TTF, TTF_SIZE);
	if (!p_font) {
		Logger::log(ERROR, "Can't open ttf", TTF_GetError());
		return false;
	} else
		Logger::log(DEBUG, "Open ttf", TTF);

	SDL_Rect _rect;
	_rect.x = _rect.y = _rect.w = _rect.h = 0;

	this->initFile(this->p_appWin->p_renderer, _rect, p_font);
	this->initSettings(this->p_appWin->p_renderer, _rect, p_font);
	this->initHelp(this->p_appWin->p_renderer, _rect, p_font);

	TTF_CloseFont(p_font);
	return true;
}

bool MainMenu::initFile(SDL_Renderer* _p_renderer, SDL_Rect& _rect, TTF_Font* p_font) {
	Menu* p_menu = new Menu(&this->menu, MENU_FILE, _p_renderer, _rect, p_font, FLAG_MENU_VISIBLE);
	this->menu.add(p_menu);
	SDL_Rect tmp_rect = _rect;
	// tmp_rect.x = tmp_rect.y = tmp_rect.w = tmp_rect.h = 0;
	tmp_rect.y += p_menu->getRect()->h;
	_rect.x += p_menu->getRect()->w;
	Menu* next_menu = new Menu(p_menu, MENU_FILE_OPEN, _p_renderer, tmp_rect, p_font, FLAG_MENU_ITEM, nullptr);
	p_menu->add(next_menu);
	tmp_rect.y += next_menu->getRect()->h;
	next_menu = new Menu(p_menu, MENU_FILE_SAVE, _p_renderer, tmp_rect, p_font, FLAG_MENU_ITEM, nullptr);
	p_menu->add(next_menu);
	tmp_rect.y += next_menu->getRect()->h;
	next_menu = new Menu(p_menu, MENU_FILE_EXIT, _p_renderer, tmp_rect, p_font, FLAG_MENU_ITEM, &m_exit);
	p_menu->add(next_menu);
	return true;
}

bool MainMenu::initSettings(SDL_Renderer* _p_renderer, SDL_Rect& _rect, TTF_Font* p_font) {
	Menu* p_menu = new Menu(&this->menu, MENU_SETTTINGS, _p_renderer, _rect, p_font, FLAG_MENU_VISIBLE);
	this->menu.add(p_menu);
	SDL_Rect tmp_rect = _rect;
	_rect.x += p_menu->getRect()->w;
	tmp_rect.y += p_menu->getRect()->h;
	Menu* next_menu = new Menu(p_menu, MENU_SETTTINGS_WINDOW, _p_renderer, tmp_rect, p_font, FLAG_MENU_ITEM, nullptr);
	p_menu->add(next_menu);
	tmp_rect.y += next_menu->getRect()->h;
	next_menu = new Menu(p_menu, MENU_SETTTINGS_WINDOW, _p_renderer, tmp_rect, p_font, FLAG_MENU_ITEM, nullptr);
	p_menu->add(next_menu);
	tmp_rect.y += next_menu->getRect()->h;
	next_menu = new Menu(p_menu, MENU_SETTTINGS_WINDOW, _p_renderer, tmp_rect, p_font, FLAG_MENU_ITEM, nullptr);
	p_menu->add(next_menu);
	tmp_rect.y += next_menu->getRect()->h;
	next_menu = new Menu(p_menu, MENU_SETTTINGS_WINDOW, _p_renderer, tmp_rect, p_font, FLAG_MENU_ITEM, nullptr);
	p_menu->add(next_menu);
	tmp_rect.y += next_menu->getRect()->h;
	next_menu = new Menu(p_menu, MENU_SETTTINGS_WINDOW, _p_renderer, tmp_rect, p_font, FLAG_MENU_ITEM, nullptr);
	p_menu->add(next_menu);
	return true;
}

bool MainMenu::initHelp(SDL_Renderer* _p_renderer, SDL_Rect& _rect, TTF_Font* p_font) {
	Menu* p_menu = new Menu(&this->menu, MENU_HELP, _p_renderer, _rect, p_font, FLAG_MENU_VISIBLE);
	this->menu.add(p_menu);
	SDL_Rect tmp_rect = _rect;
	_rect.x += p_menu->getRect()->w;
	tmp_rect.y += p_menu->getRect()->h;
	Menu* next_menu = new Menu(p_menu, MENU_HELP_ABOUT, _p_renderer, tmp_rect, p_font, FLAG_MENU_ITEM, nullptr);
	p_menu->add(next_menu);
	tmp_rect.y += next_menu->getRect()->h;
	next_menu = new Menu(p_menu, MENU_HELP_VERSION, _p_renderer, tmp_rect, p_font, FLAG_MENU_ITEM, nullptr);
	p_menu->add(next_menu);
	return true;
}

void MainMenu::draw() {
	this->menu.draw();
}

bool MainMenu::isVisible() {
	return this->menu.isVisible();
}

void MainMenu::click(SDL_Point* p_point) {
	this->menu.hideAll();
	this->menu.clickAll(p_point);
}

void MainMenu::toggling() {
	Logger::log(DEBUG, "Toggling main menu");
	this->visible = !this->visible;
	if (this->visible)
		this->menu.showSubmenu();
	else
		this->menu.hideAll();
}
