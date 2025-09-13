#include "logger.hpp"
#include "graphics.hpp"
#include "app_window.hpp"


AppWindow::AppWindow(const char* _title, int _w, int _h, Uint32 _flags): title(_title), w(_w), h(_h), flags(_flags)
{}

AppWindow::~AppWindow() {
	// Destroy the renderer
	if ( this->p_renderer )
		SDL_DestroyRenderer(p_renderer);
	
	// Destroy the window. This will also destroy the surface
	if ( this->p_window )
		SDL_DestroyWindow( this->p_window );
}

bool AppWindow::init() {

	if (!SDL_CreateWindowAndRenderer("Hello World", this->w, this->h, flags, &this->p_window, &this->p_renderer)) {
		Logger::log(ERROR, "SDL reate window", SDL_GetError());
		return false;
	}
	Logger::log(DEBUG, "SDL create windoe and renderer");
	return true;
}
