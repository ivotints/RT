#include <iterator>
#include "menu.hpp"
#include "logger.hpp"
#include "app_window.hpp"

Menu::Menu(const std::string& _title, AppWindow* p_appWin, SDL_Rect _rect, TTF_Font* p_font, char _flags, bool (*_F)()) : title(_title), rect(_rect), flags(_flags), F(_F)
{
	Logger::log(DEBUG, "Create Menu", _title);
	// Render text into a surface (CPU memory)
	SDL_Color color = {MENU_FONT_COLOR >> 24 & 0XFF,	// R
						MENU_FONT_COLOR >> 16 & 0XFF,	// G
						MENU_FONT_COLOR >> 8 & 0XFF,	// B
						MENU_FONT_COLOR & 0XFF};		// A

	SDL_Surface* p_surface = TTF_RenderText_Solid(p_font, MENU_FILE, color);
	if (!p_surface) {
		Logger::log(ERROR, "TTF_RenderText_Solid", SDL_GetError());
	} else
		Logger::log(DEBUG, "TTF_RenderText_Solid - OK");

	// Convert surface → texture (GPU memory)
	SDL_Texture* p_textTexture = SDL_CreateTextureFromSurface(p_appWin->p_renderer, p_surface);
	SDL_FreeSurface(p_surface);
	if (!p_textTexture) {
		Logger::log(ERROR, "SDL_CreateTextureFromSurface", SDL_GetError());
	} else
		Logger::log(DEBUG, "SDL_CreateTextureFromSurface - OK");

	// Query texture size
	SDL_QueryTexture(this->p_texture, nullptr, nullptr, &this->rect.w, &this->rect.h);

	// Create render target texture once (same size as menu bar)
	this->p_texture = SDL_CreateTexture(
		p_appWin->p_renderer,
		SDL_PIXELFORMAT_RGBA8888,
		SDL_TEXTUREACCESS_TARGET,
		100, 50
	);
	if (!this->p_texture) {
		Logger::log(ERROR, "SDL_CreateTexture", SDL_GetError());
	} else
		Logger::log(DEBUG, "SDL_CreateTexture - OK");

	// Switch renderer target to menuTexture
	SDL_SetRenderTarget(p_appWin->p_renderer, this->p_texture);
	// Clear it with transparent background
	SDL_SetRenderDrawBlendMode(p_appWin->p_renderer, SDL_BLENDMODE_ADD);
	SDL_SetRenderDrawColor(p_appWin->p_renderer,
							MENU_BG_COLOR >> 24 & 0xFF,
							MENU_BG_COLOR >> 16 & 0xFF,
							MENU_BG_COLOR >> 8 & 0xFF,
							MENU_BG_COLOR & 0xFF);
	SDL_RenderFillRect(p_appWin->p_renderer, nullptr);
	// Draw text items into this->p_texture
	this->rect.w = 100;
	this->rect.h = 50;
	SDL_RenderCopy(p_appWin->p_renderer, p_textTexture, nullptr, &this->rect);

	// Switch back to default target (the window)
	SDL_SetRenderTarget(p_appWin->p_renderer, nullptr);
}

Menu::~Menu()
{
	Logger::log(DEBUG, "Delete Menu", this->title);
	if ( this->p_texture )
		SDL_DestroyTexture( this->p_texture );
	if ( this->p_texture_click )
		SDL_DestroyTexture( this->p_texture_click) ;
	std::vector<Menu*>::iterator it = this->menu.begin();
	for (; it != this->menu.end(); ++it) {
		delete *it;
	}
}

void Menu::add(Menu* p_menu) {
	this->menu.push_back(p_menu);
}

bool Menu::draw() {
	if (this->flags & FLAG_MENU_SHOW)
		return false;	
	return true;
}

SDL_Texture* Menu::getTexture() {
	if (this->flags & FLAG_MENU_SHOW)
		return this->p_texture;
	return NULL;
}

SDL_Rect* Menu::getRect() {
	return &this->rect;
}

void Menu::togglingFlag(char _flag) {
	this->flags = this->flags ^ _flag;
	if ( !(this->flags & FLAG_MENU_SHOW) ) {
		std::vector<Menu*>::iterator it = this->menu.begin();
		for (; it != this->menu.end(); ++it) {
			((Menu*)*it)->togglingFlag(FLAG_MENU_SHOW);
		}
	}
}
