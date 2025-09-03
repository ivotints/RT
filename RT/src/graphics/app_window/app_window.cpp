#include "app_window.hpp"
#include "graphics.hpp"
#include "logger.hpp"

AppWindow::AppWindow(const char* _title, int _w, int _h, SDL_WindowFlags _flags): title(_title), w(_w), h(_h), flags(_flags) {
}

AppWindow::~AppWindow() {
	// Destroy the window. This will also destroy the surface
	if ( this->window )
		SDL_DestroyWindow( this->window );
}

bool AppWindow::init() {
	// Create window
	this->window = SDL_CreateWindow( this->title,
		SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
		this->w, this->h, flags );
	// Make sure creating the window succeeded
	if ( !this->window ) {
		Logger::log(ERROR, "Create window:");
		Logger::log(ERROR, SDL_GetError());
		// system("pause");
		return false;
	}
	
	// Get the surface from the window
	this->winSurface = SDL_GetWindowSurface( this->window );
	// Make sure getting the surface succeeded
	if ( !this->winSurface ) {
		Logger::log(ERROR, "Getting surface:");
		Logger::log(ERROR, SDL_GetError());
		// system("pause");
		return false;
	}
	return true;
}