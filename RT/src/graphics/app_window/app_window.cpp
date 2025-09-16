#include "logger.hpp"
#include "graphics.hpp"
#include "app_window.hpp"


AppWindow::AppWindow(const char* _title, Uint16 _flags, Uint32 _sdl_window_flags)
	: title(_title), flags(_flags), sdl_window_flags(_sdl_window_flags)
{}

AppWindow::~AppWindow()
{}

bool AppWindow::init(World* _p_world) {
	Logger::log(DEBUG, "SDL try to create window and renderer");
	this->p_world = _p_world;
	if (!SDL_CreateWindowAndRenderer(this->title, this->width, this->height, this->sdl_window_flags, &this->p_window, &this->p_renderer)) {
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
		this->p_background_texture = SDL_CreateTextureFromSurface(this->p_renderer, p_surface);
		SDL_DestroySurface(p_surface); // surface больше не нужна
		p_surface = nullptr;
		SDL_SetTextureBlendMode(this->p_background_texture, SDL_BLENDMODE_NONE);
	}
	this->createProjectionTexture();
	return true;
}

void AppWindow::createProjectionTexture() {
	Logger::log(DEBUG, "Create projection texture");
	SDL_GetWindowSize(this->p_window, &this->width, &this->height);
	if (p_projection_texture)
		SDL_DestroyTexture(p_projection_texture);
	this->p_projection_texture = SDL_CreateTexture(
		this->p_renderer,
		SDL_PIXELFORMAT_RGBA8888,
		SDL_TEXTUREACCESS_TARGET,
		this->width,
		this->height
	);
}

void AppWindow::setFlag(Uint16 flag) {
	this->flags |= flag;	// Устанавливаем биты
}

void AppWindow::resetFlag(Uint16 flag) {
	this->flags &= ~flag;	// Сбрасываем биты
}

bool AppWindow::isFlagSet(Uint16 flag) {
	return (this->flags & flag) != 0;	// Проверяем биты
}

bool AppWindow::toggleFlag(Uint16 flag) {
	this->flags ^= flag;	// Переключаем биты
	return (this->flags & flag) != 0;
}

void AppWindow::quit() {
	if (this->p_background_texture) {
		SDL_DestroyTexture(this->p_background_texture);
		this->p_background_texture = nullptr;
	}
	if (this->p_projection_texture) {
		SDL_DestroyTexture(this->p_projection_texture);
		this->p_projection_texture = nullptr;
	}
	if (this->p_main_menu) {
		delete this->p_main_menu;
		this->p_main_menu = nullptr;
	}
	if (this->p_renderer)
		SDL_DestroyRenderer(this->p_renderer);
	if (this->p_window)
		SDL_DestroyWindow(this->p_window);
}

void AppWindow::drawObjects() {
	SDL_Surface* p_surface = SDL_CreateSurface(
		this->p_projection_texture->w,
		this->p_projection_texture->h,
		this->p_projection_texture->format
	);
	SDL_memset(p_surface, 0, p_surface->h * p_surface->pitch);
	this->p_world->drawObjects(p_surface);
	
	if (this->p_background_texture)
		SDL_DestroyTexture(this->p_background_texture);
	this->p_background_texture = SDL_CreateTextureFromSurface(this->p_renderer, p_surface);
	SDL_DestroySurface(p_surface);
}
