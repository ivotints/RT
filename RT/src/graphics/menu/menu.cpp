#include <iterator>
#include "logger.hpp"
#include "graphics.hpp"
#include "menu.hpp"
#include "app_window.hpp"

Menu::Menu(const std::string& _title, AppWindow* p_appWin, SDL_Rect _rect, TTF_Font* p_font, Uint8 _flags, bool (*_F)()) : title(_title), rect(_rect), flags(_flags), F(_F)
{
	Logger::log(DEBUG, "Create Menu", _title);
	RGBA f_color, bg_color;
	f_color.RGBA = MENU_FONT_COLOR;
	bg_color.RGBA = MENU_BG_COLOR;
	this->p_texture = this->createTexture(p_font, f_color, bg_color, p_appWin->p_renderer);
	f_color.RGBA = MENU_FONT_COLOR_CLICK;
	bg_color.RGBA = MENU_BG_COLOR_CLICK;
	this->p_texture_click = this->createTexture(p_font, f_color, bg_color, p_appWin->p_renderer);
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

SDL_Texture* Menu::createTexture(TTF_Font* p_font, RGBA& f_color, RGBA& bg_color, SDL_Renderer* p_renderer) {
	SDL_Texture* _p_texture;

	// Render text into a surface (CPU memory)
	
	SDL_Color color = { f_color.ABGR_4[3], f_color.ABGR_4[2], f_color.ABGR_4[1], f_color.ABGR_4[0] };

	SDL_Surface* p_surface = TTF_RenderText_Solid(p_font, this->title.c_str(), color);
	if (!p_surface) {
		Logger::log(ERROR, "TTF_RenderText_Solid", SDL_GetError());
	} else
		Logger::log(DEBUG, "TTF_RenderText_Solid - OK");

	// Convert surface → texture (GPU memory)
	SDL_Texture* p_textTexture = SDL_CreateTextureFromSurface(p_renderer, p_surface);
	SDL_FreeSurface(p_surface);
	if (!p_textTexture) {
		Logger::log(ERROR, "SDL_CreateTextureFromSurface", SDL_GetError());
	} else
		Logger::log(DEBUG, "SDL_CreateTextureFromSurface - OK");
	SDL_SetTextureBlendMode(p_textTexture, SDL_BLENDMODE_BLEND);
	// Query texture size
	SDL_Rect tmp_rect;
	tmp_rect.x = tmp_rect.y = tmp_rect.w = tmp_rect.h = 0;
	SDL_QueryTexture(p_textTexture, nullptr, nullptr, &tmp_rect.w, &tmp_rect.h);

	this->rect.w = tmp_rect.w + MENU_HORIZONTAL_PADDING * 2;
	this->rect.h = tmp_rect.h + MENU_VERTICAL_PADDING * 2;
	// Create render target texture once (same size as menu bar)
	_p_texture = SDL_CreateTexture(
		p_renderer,
		SDL_PIXELFORMAT_RGBA8888,
		SDL_TEXTUREACCESS_TARGET,
		this->rect.w,
		this->rect.h
	);
	if (!_p_texture) {
		Logger::log(ERROR, "SDL_CreateTexture", SDL_GetError());
	} else
		Logger::log(DEBUG, "SDL_CreateTexture - OK");
	SDL_SetTextureBlendMode(_p_texture, SDL_BLENDMODE_BLEND);

	// Switch renderer target to menuTexture
	SDL_SetRenderTarget(p_renderer, _p_texture);
	// Clear it with transparent background
	SDL_SetRenderDrawBlendMode(p_renderer, SDL_BLENDMODE_NONE);
	SDL_SetRenderDrawColor( p_renderer, bg_color.ABGR_4[3], bg_color.ABGR_4[2], bg_color.ABGR_4[1], bg_color.ABGR_4[0] );
	SDL_RenderFillRect(p_renderer, nullptr);
	
	// Draw text items into this->p_texture
	tmp_rect.x = MENU_HORIZONTAL_PADDING;
	// tmp_rect.y = MENU_VERTICAL_PADDING;
	SDL_RenderCopy(p_renderer, p_textTexture, nullptr, &tmp_rect);
	SDL_DestroyTexture( p_textTexture );

	// Switch back to default target (the window)
	SDL_SetRenderTarget(p_renderer, nullptr);

	return _p_texture;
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
