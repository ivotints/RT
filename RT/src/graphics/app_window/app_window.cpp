#include "logger.hpp"
#include "graphics.hpp"
#include "app_window.hpp"


AppWindow::AppWindow(const char* _title, int _w, int _h, Uint32 _flags): title(_title), w(_w), h(_h), flags(_flags)
{}

AppWindow::~AppWindow()
{}

bool AppWindow::init() {
	Logger::log(DEBUG, "SDL try to create window and renderer");
	if (!SDL_CreateWindowAndRenderer("RT", this->w, this->h, flags, &this->p_window, &this->p_renderer)) {
		Logger::log(ERROR, "SDL reate window", SDL_GetError());
		return false;
	}
	Logger::log(DEBUG, "SDL create window and renderer - OK");
	
	p_main_menu = new MainMenu;
	this->p_main_menu->init(this);
	
	SDL_Surface* p_surface = IMG_Load(BACKGROUND_IMG);
	if (!p_surface) {
		Logger::log(ERROR, "Unable to load backgroud image", SDL_GetError());
	} else{
		Logger::log(DEBUG, "Load backgroud image", BACKGROUND_IMG);
		this->p_background = SDL_CreateTextureFromSurface(this->p_renderer, p_surface);
		SDL_DestroySurface(p_surface); // surface больше не нужна
		p_surface = nullptr;
		SDL_SetTextureBlendMode(this->p_background, SDL_BLENDMODE_NONE);
	}
	return true;
}

void AppWindow::quit() {
	if (this->p_background)
		SDL_DestroyTexture(this->p_background);
	if (this->p_main_menu)
		delete p_main_menu;
	if (this->p_renderer)
		SDL_DestroyRenderer(this->p_renderer);
	if (this->p_window)
		SDL_DestroyWindow(this->p_window);
}
