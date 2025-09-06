#include "SDL_ttf.h"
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
