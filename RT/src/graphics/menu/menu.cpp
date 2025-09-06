#include <iterator>
#include "logger.hpp"
#include "graphics.hpp"
#include "menu.hpp"
#include "app_window.hpp"

Menu::Menu() : title(".")
{
	this->flags = FLAG_MENU_MAIN;
	this->rect.x = this->rect.y = this->rect.w = this->rect.h = 0;
	this->F = nullptr;
}

Menu::Menu(Menu* _p_parent, const std::string& _title, SDL_Renderer* _p_renderer, SDL_Rect _rect, TTF_Font* p_font, Uint8 _flags, bool (*_F)()) :
	p_parent(_p_parent), title(_title), p_renderer(_p_renderer), rect(_rect), flags(_flags), F(_F)
{
	Logger::log(DEBUG, "Create Menu", _title);
	RGBA f_color, bg_color;
	f_color.RGBA = MENU_FONT_COLOR;
	bg_color.RGBA = MENU_BG_COLOR;
	this->p_texture = this->createTexture(p_font, f_color, bg_color);
	f_color.RGBA = MENU_FONT_COLOR_CLICK;
	bg_color.RGBA = MENU_BG_COLOR_CLICK;
	this->p_texture_select = this->createTexture(p_font, f_color, bg_color);
}

Menu::~Menu()
{
	Logger::log(DEBUG, "Delete Menu", this->title);
	if ( this->p_texture )
		SDL_DestroyTexture(this->p_texture);
	if ( this->p_texture_select )
		SDL_DestroyTexture(this->p_texture_select) ;
	std::vector<Menu*>::iterator it = this->menu.begin();
	for (; it != this->menu.end(); ++it) {
		delete *it;
	}
}

SDL_Texture* Menu::createTexture(TTF_Font* p_font, RGBA& f_color, RGBA& bg_color) {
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

bool Menu::draw() {
	SDL_Texture* p_tmpTexture;
	if (this->flags & FLAG_MENU_SELECTED)
		p_tmpTexture = this->p_texture_select;
	else
		p_tmpTexture = this->p_texture;

	if ( this->flags & FLAG_MENU_VISIBLE && p_tmpTexture )
		SDL_RenderCopy(this->p_renderer, p_tmpTexture, nullptr, &this->rect);
	std::vector<Menu*>::iterator it = this->menu.begin();
	for (; it != this->menu.end(); ++it)
		((Menu*)*it)->draw();
	return true;
}

SDL_Rect* Menu::getRect() {
	return &this->rect;
}

bool Menu::clickAll(SDL_Point* p_point) {
	Menu* p_menu;
	std::vector<Menu*>::iterator it = this->menu.begin();
	for (; it != this->menu.end(); ++it) {
		p_menu = *it;
		if (SDL_PointInRect(p_point, p_menu->getRect())) {
			if (p_menu->isSelected())
				p_menu->selected(false);
			else {
				p_menu->selected(true);
				Logger::log(DEBUG, "Menu click", p_menu->title);
			}
		}
		p_menu->clickAll(p_point);
	}
	return false;
}

void Menu::visible(bool b) {
	if (b)
		this->setFlag(FLAG_MENU_VISIBLE);
	else {
		this->unsetFlag(FLAG_MENU_VISIBLE);
		this->hideAll();
	}
}

bool Menu::isVisible() {
	return this->flags & FLAG_MENU_VISIBLE;
}

void Menu::setFlag(Uint8 _flags) {
	this->flags = this->flags | _flags;
}

void Menu::unsetFlag(Uint8 _flags) {
	this->flags = this->flags & (0b11111111 ^ _flags);
}

bool Menu::checkFlag(Uint8 _flags) {
	return this->flags & _flags;
}

void Menu::togglingFlag(Uint8 _flags) {
	this->flags = this->flags ^ _flags;
}

void Menu::selected(bool b) {

	if (b) {
		this->setFlag(FLAG_MENU_SELECTED);
		this->showSubmenu();
		if (this->p_parent)
			this->p_parent->selected(true);
	} else {
		this->unsetFlag(FLAG_MENU_SELECTED);
		this->hideAll();
	}
}

bool Menu::isSelected() {
	return this->flags & FLAG_MENU_SELECTED;
}

void Menu::showSubmenu() {
	Menu* p_menu;
	std::vector<Menu*>::iterator it = this->menu.begin();
	for (; it != this->menu.end(); ++it) {
		p_menu = *it;
		p_menu->visible(true);
	}
}

void Menu::hideAll() {
	Menu* p_menu;
	std::vector<Menu*>::iterator it = this->menu.begin();
	for (; it != this->menu.end(); ++it) {
		p_menu = *it;
		p_menu->selected(false);
		if (!p_menu->checkFlag(FLAG_MENU_MAIN))
			p_menu->visible(false);
		p_menu->hideAll();
	}
}
