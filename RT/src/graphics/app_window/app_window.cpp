#include "SDL_ttf.h"
#include "logger.hpp"
#include "graphics.hpp"
#include "app_window.hpp"


AppWindow::AppWindow(const char* _title, int _w, int _h, SDL_WindowFlags _flags): title(_title), w(_w), h(_h), flags(_flags) {
}

AppWindow::~AppWindow() {
	// Destroy the menu
	std::vector<Menu*>::iterator it = this->menu.begin();
	for (; it != this->menu.end(); ++it) {
		delete *it;
	}

	// Destroy the renderer
	if ( this->p_renderer )
		SDL_DestroyRenderer(p_renderer);
	
	// Destroy the window. This will also destroy the surface
	if ( this->p_window )
		SDL_DestroyWindow( this->p_window );
}

bool AppWindow::init() {
	// Create window
	this->p_window = SDL_CreateWindow( this->title,
		SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
		this->w, this->h, flags );
	// Make sure creating the window succeeded
	if ( !this->p_window ) {
		Logger::log(ERROR, "SDL reate window", SDL_GetError());
		return false;
	} else
		Logger::log(DEBUG, "SDL create window");
	
	this->p_renderer = SDL_CreateRenderer( this->p_window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC );
	if (!this->p_renderer) {
		Logger::log(ERROR, "SDL create renderer", SDL_GetError());
		return false;
	} else
		Logger::log(DEBUG, "SDL rreate renderer");

	return true;
}

bool AppWindow::initMenu() {
	TTF_Font* p_font = TTF_OpenFont(TTF, TTF_SIZE);
	if (!p_font) {
		Logger::log(ERROR, "Can't open ttf", TTF_GetError());
		return false;
	} else
		Logger::log(DEBUG, "Open ttf", TTF);

	SDL_Rect _rect;
	_rect.x = _rect.y = _rect.w = _rect.h = 0;
	Menu* p_menu = new Menu(MENU_FILE, this, _rect, p_font, FLAG_MENU_VISIBLE | FLAG_MENU_VERTICAL);
	this->menu.push_back(p_menu);
	_rect.x = p_menu->getRect()->w;
	p_menu = new Menu(MENU_HELP, this, _rect, p_font, FLAG_MENU_VISIBLE | FLAG_MENU_VERTICAL);
	this->menu.push_back(p_menu);
	TTF_CloseFont(p_font);
	return true;
}

void AppWindow::drawMenu() {
	std::vector<Menu*>::iterator it = this->menu.begin();
	for (; it != this->menu.end(); ++it) {
		((Menu*)*it)->draw(this->p_renderer);
	}
}

void AppWindow::togglingMenu() {
	std::vector<Menu*>::iterator it = this->menu.begin();
	Logger::log(DEBUG, "Toggling main menu");
	for (; it != this->menu.end(); ++it) {
		((Menu*)*it)->visible(!((Menu*)*it)->checkFlag(FLAG_MENU_VISIBLE));
	}
}
