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
	this->p_texture = SDL_CreateTextureFromSurface(p_appWin->p_renderer, p_surface);
	SDL_FreeSurface(p_surface);
	if (!this->p_texture) {
		Logger::log(ERROR, "SDL_CreateTextureFromSurface", SDL_GetError());
	} else
		Logger::log(DEBUG, "SDL_CreateTextureFromSurface - OK");

	// Query texture size
	SDL_QueryTexture(this->p_texture, nullptr, nullptr, &this->rect.w, &this->rect.h);
	Logger::log(DEBUG, "SDL_CreateTextureFromSurface - OK");
}

Menu::~Menu()
{
	Logger::log(DEBUG, "Delete Menu", this->title);
	if ( this->p_texture )
		SDL_DestroyTexture( this->p_texture );
	if ( this->p_texture_click )
		SDL_DestroyTexture( this->p_texture_click) ;
	std::vector<Menu*>::iterator it = this->menus.begin();
	for (; it != this->menus.end(); ++it) {
		delete *it;
	}
}

void Menu::add(Menu* p_menu) {
	this->menus.push_back(p_menu);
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
