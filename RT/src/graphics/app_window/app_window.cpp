#include "SDL_ttf.h"
#include "app_window.hpp"
#include "graphics.hpp"
#include "logger.hpp"

AppWindow::AppWindow(const char* _title, int _w, int _h, SDL_WindowFlags _flags): title(_title), w(_w), h(_h), flags(_flags) {
}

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
		Logger::log(ERROR, "SDL Create Window:");
		Logger::log(ERROR, SDL_GetError());
		return false;
	} else
		Logger::log(DEBUG, "SDL Create Window");
	
	// // Get the surface from the window
	// this->p_winSurface = SDL_GetWindowSurface( this->p_window );
	// // Make sure getting the surface succeeded
	// if ( !this->p_winSurface ) {
	// 	Logger::log(ERROR, "RDL Getting Window Surface:");
	// 	Logger::log(ERROR, SDL_GetError());
	// 	return false;
	// } else
	// 	Logger::log(DEBUG, "SDL Get Window Surface");

	this->p_renderer = SDL_CreateRenderer( this->p_window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC );
    if (!this->p_renderer) {
		Logger::log(ERROR, "SDL Create Renderer:");
		Logger::log(ERROR, SDL_GetError());
		return false;
    } else
		Logger::log(DEBUG, "SDL Create Renderer");

	return true;
}

bool AppWindow::initMenu() {
	return this->mainMenu.create(this);
}