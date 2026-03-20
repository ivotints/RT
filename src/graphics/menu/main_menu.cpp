#include "main_menu.hpp"
#include "logger.hpp"
#include "graphics.hpp"
#include "app_window.hpp"
#include "menu.hpp"
#include "menu_f.hpp"

MainMenu::MainMenu(AppWindow* _p_appWin) :
	p_appWin(_p_appWin)
{}

MainMenu::~MainMenu() {
}

bool MainMenu::init() {
	TTF_Font* p_font = TTF_OpenFont(TTF, TTF_SIZE);
	if (!p_font) {
		Logger::log(ERROR, "Can't open ttf", SDL_GetError());
		return false;
	} else
		Logger::log(DEBUG, "Open ttf", TTF);

	SDL_FRect _rect;
	_rect.x = _rect.y = _rect.w = _rect.h = 0.f;

	this->initFile(this->p_appWin->p_renderer, _rect, p_font);
	this->initSettings(this->p_appWin->p_renderer, _rect, p_font);
	this->initHelp(this->p_appWin->p_renderer, _rect, p_font);

	TTF_CloseFont(p_font);
	return true;
}

bool MainMenu::initFile(SDL_Renderer* _p_renderer, SDL_FRect& _frect, TTF_Font* p_font) {
	Menu* p_menu = new Menu(&this->menu, MENU_FILE, _p_renderer, _frect, p_font, FLAG_MENU_VISIBLE | FLAG_MENU_HORIZONTAL);
	this->menu.add(p_menu);
	SDL_FRect tmp_frect = _frect;
	tmp_frect.y += p_menu->getFRectPtr()->h;
	_frect.x += p_menu->getFRectPtr()->w;
	Menu* next_menu = new Menu(p_menu, MENU_FILE_OPEN, _p_renderer, tmp_frect, p_font, FLAG_MENU_ITEM, nullptr);
	p_menu->add(next_menu);
	tmp_frect.y += next_menu->getFRectPtr()->h;
	next_menu = new Menu(p_menu, MENU_FILE_SAVE, _p_renderer, tmp_frect, p_font, FLAG_MENU_ITEM, &m_save, p_appWin);
	p_menu->add(next_menu);
	tmp_frect.y += next_menu->getFRectPtr()->h;
	next_menu = new Menu(p_menu, MENU_FILE_EXIT, _p_renderer, tmp_frect, p_font, FLAG_MENU_ITEM, &m_exit);
	p_menu->add(next_menu);
	p_menu->setMaxW();
	return true;
}

bool MainMenu::initSettings(SDL_Renderer* _p_renderer, SDL_FRect& _frect, TTF_Font* p_font) {
	Menu* p_menu = new Menu(&this->menu, MENU_SETTTINGS, _p_renderer, _frect, p_font, FLAG_MENU_VISIBLE | FLAG_MENU_HORIZONTAL);
	this->menu.add(p_menu);
	SDL_FRect tmp_frect = _frect;
	_frect.x += p_menu->getFRectPtr()->w;
	tmp_frect.y += p_menu->getFRectPtr()->h;
	Menu* next_menu = new Menu(p_menu, MENU_SETTTINGS_WINDOW, _p_renderer, tmp_frect, p_font, FLAG_MENU_ITEM, nullptr);
	p_menu->add(next_menu);
	tmp_frect.y += next_menu->getFRectPtr()->h;
	next_menu = new Menu(p_menu, MENU_SETTTINGS_WINDOW, _p_renderer, tmp_frect, p_font, FLAG_MENU_ITEM, nullptr);
	p_menu->add(next_menu);
	tmp_frect.y += next_menu->getFRectPtr()->h;
	next_menu = new Menu(p_menu, MENU_SETTTINGS_WINDOW, _p_renderer, tmp_frect, p_font, FLAG_MENU_ITEM, nullptr);
	p_menu->add(next_menu);
	tmp_frect.y += next_menu->getFRectPtr()->h;
	next_menu = new Menu(p_menu, MENU_SETTTINGS_WINDOW, _p_renderer, tmp_frect, p_font, FLAG_MENU_ITEM, nullptr);
	p_menu->add(next_menu);
	tmp_frect.y += next_menu->getFRectPtr()->h;
	next_menu = new Menu(p_menu, "MENU_SETTTINGS_WINDOW", _p_renderer, tmp_frect, p_font, 0);
	p_menu->add(next_menu);
	p_menu->setMaxW();
	// ======================================== Sun sub menu ========================================
	SDL_FRect tmp_subRect = tmp_frect;
	tmp_subRect.x += next_menu->getFRectPtr()->w;
	Menu* sub_menu = new Menu(next_menu, MENU_SETTTINGS_WINDOW, _p_renderer, tmp_subRect, p_font, FLAG_MENU_ITEM);
	next_menu->add(sub_menu);
	tmp_subRect.y += sub_menu->getFRectPtr()->h;
	sub_menu = new Menu(next_menu, MENU_SETTTINGS_WINDOW, _p_renderer, tmp_subRect, p_font, FLAG_MENU_ITEM);
	next_menu->add(sub_menu);
	tmp_subRect.y += sub_menu->getFRectPtr()->h;
	sub_menu = new Menu(next_menu, MENU_SETTTINGS_WINDOW, _p_renderer, tmp_subRect, p_font, FLAG_MENU_ITEM);
	next_menu->add(sub_menu);
	tmp_subRect.y += sub_menu->getFRectPtr()->h;
	sub_menu = new Menu(next_menu, MENU_SETTTINGS_WINDOW, _p_renderer, tmp_subRect, p_font, FLAG_MENU_ITEM);
	next_menu->add(sub_menu);
	next_menu->setMaxW();
	// ====================================== End sun sub menu ======================================
	return true;
}

bool MainMenu::initHelp(SDL_Renderer* _p_renderer, SDL_FRect& _frect, TTF_Font* p_font) {
	Menu* p_menu = new Menu(&this->menu, MENU_HELP, _p_renderer, _frect, p_font, FLAG_MENU_VISIBLE | FLAG_MENU_HORIZONTAL);
	this->menu.add(p_menu);
	SDL_FRect tmp_frect = _frect;
	_frect.x += p_menu->getFRectPtr()->w;
	tmp_frect.y += p_menu->getFRectPtr()->h;
	Menu* next_menu = new Menu(p_menu, MENU_HELP_ABOUT, _p_renderer, tmp_frect, p_font, FLAG_MENU_ITEM, nullptr);
	p_menu->add(next_menu);
	tmp_frect.y += next_menu->getFRectPtr()->h;
	next_menu = new Menu(p_menu, MENU_HELP_VERSION, _p_renderer, tmp_frect, p_font, FLAG_MENU_ITEM, nullptr);
	p_menu->add(next_menu);
	p_menu->setMaxW();
	return true;
}

void MainMenu::draw() {
	this->menu.draw();
}

bool MainMenu::isVisible() {
	return this->menu.isVisible();
}

void MainMenu::click(SDL_FPoint* p_fpoint) {
	if (!this->menu.click(p_fpoint))
		this->menu.reset();
}

void MainMenu::toggling() {
	Logger::log(DEBUG, "Toggling main menu");
	if (this->menu.isSelected())
		this->menu.unselect();
	else
		this->menu.select();
}
