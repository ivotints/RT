#include <iterator>
#include "menu.hpp"
#include "logger.hpp"
#include "app_window.hpp"
#include "graphics.hpp"

Menu::Menu(const std::string& _title, AppWindow* p_appWin, SDL_Rect _rect, TTF_Font* p_font, Uint8 _flags, bool (*_F)()) : title(_title), rect(_rect), flags(_flags), F(_F)
{
	Logger::log(DEBUG, "Create Menu", _title);
	// Render text into a surface (CPU memory)
	RGBA _color;
	_color.RGBA = MENU_FONT_COLOR;
	SDL_Color color = { _color.ABGR_4[3], _color.ABGR_4[2], _color.ABGR_4[1], _color.ABGR_4[0] };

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
	SDL_SetTextureBlendMode(p_textTexture, SDL_BLENDMODE_BLEND);
	// Query texture size
	SDL_QueryTexture(p_textTexture, nullptr, nullptr, &this->rect.w, &this->rect.h);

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
	SDL_SetTextureBlendMode(this->p_texture, SDL_BLENDMODE_BLEND);

	// Switch renderer target to menuTexture
	SDL_SetRenderTarget(p_appWin->p_renderer, this->p_texture);
	// Clear it with transparent background
	SDL_SetRenderDrawBlendMode(p_appWin->p_renderer, SDL_BLENDMODE_NONE);
	_color.RGBA = MENU_BG_COLOR;
	SDL_SetRenderDrawColor( p_appWin->p_renderer, _color.ABGR_4[3], _color.ABGR_4[2], _color.ABGR_4[1], _color.ABGR_4[0] );
	SDL_RenderFillRect(p_appWin->p_renderer, nullptr);
	
	// Draw text items into this->p_texture
	this->rect.w = 100;
	this->rect.h = 50;

	SDL_RenderCopy(p_appWin->p_renderer, p_textTexture, nullptr, NULL);
	SDL_DestroyTexture( p_textTexture );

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

bool Menu::draw(SDL_Renderer* p_renderer) {
	if ( this->flags & FLAG_MENU_VISIBLE && this->p_texture )
		SDL_RenderCopy(p_renderer, this->p_texture, nullptr, &this->rect);
	std::vector<Menu*>::iterator it = this->menu.begin();
	for (; it != this->menu.end(); ++it)
		((Menu*)*it)->draw(p_renderer);
	return true;
}

SDL_Rect* Menu::getRect() {
	return &this->rect;
}

void Menu::visible(bool b) {
	if (b)
		this->flags = this->flags | FLAG_MENU_VISIBLE;
	else {
		this->flags = this->flags & (0b11111111 ^ FLAG_MENU_VISIBLE);
		if ( !(this->flags & FLAG_MENU_VISIBLE) ) {
		std::vector<Menu*>::iterator it = this->menu.begin();
		for (; it != this->menu.end(); ++it)
			((Menu*)*it)->visible(false);
		}
	}
}

bool Menu::checkFlag(Uint8 _flags) {
	return this->flags & _flags;
}

void Menu::togglingFlag(Uint8 _flags) {
	this->flags = this->flags ^ _flags;
}
