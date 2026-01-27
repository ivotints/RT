#include <iterator>
#include "logger.hpp"
#include "graphics.hpp"
#include "menu.hpp"
#include "app_window.hpp"
#include "color.hpp"

Menu::Menu() : title(".")
{
	Logger::log(DEBUG, "Create Menu", "MainMenu");
	this->flags = FLAG_MENU_MAIN | FLAG_MENU_VISIBLE | FLAG_MENU_SELECTED;
	this->frect.x = this->frect.y = this->frect.w = this->frect.h = 0.f;
	this->F = nullptr;
}

Menu::Menu(Menu* _p_parent, const std::string& _title, SDL_Renderer* _p_renderer, SDL_FRect _frect, TTF_Font* p_font, Uint8 _flags, bool (*_F)(void*), void* _ptrFArg) :
	p_parent(_p_parent), title(_title), p_renderer(_p_renderer), frect(_frect), flags(_flags), F(_F), ptrFArg(_ptrFArg)
{
	Logger::log(DEBUG, "Create Menu", _title);
	Color f_color;
	f_color.setPixelFormat(MENU_FONT_COLOR);
	this->p_texture_text = this->createTextTexture(p_font, f_color);
	f_color.setPixelFormat(MENU_FONT_COLOR_CLICK);
	this->p_texture_select_text = this->createTextTexture(p_font, f_color);
	if(this->checkFlag(FLAG_MENU_HORIZONTAL))
		this->createTextures();
}

Menu::~Menu()
{
	Logger::log(DEBUG, "Delete Menu", this->title);
	if (this->p_texture)
		SDL_DestroyTexture(this->p_texture);
	if (this->p_texture_select)
		SDL_DestroyTexture(this->p_texture_select) ;
	if (this->p_texture_text)
		SDL_DestroyTexture(this->p_texture_text);
	if (this->p_texture_select_text)
		SDL_DestroyTexture(this->p_texture_select_text) ;
	std::vector<Menu*>::iterator it = this->menu.begin();
	for (; it != this->menu.end(); ++it) {
		delete *it;
	}
}

bool Menu::createTextures() {
	Color bg_color;
	bg_color.setPixelFormat(MENU_BG_COLOR);
	this->p_texture = this->createTexture(this->p_texture_text, bg_color);
	bg_color.setPixelFormat(MENU_BG_COLOR_CLICK);
	this->p_texture_select = this->createTexture(this->p_texture_select_text, bg_color);
	return true;
}

SDL_Texture* Menu::createTexture(SDL_Texture* _p_text_texture, Color& bg_color) {
	SDL_Texture* _p_texture;

	// Create render target texture once (same size as menu bar)
	_p_texture = SDL_CreateTexture(
		p_renderer,
		PIXEL_FORMAT,
		SDL_TEXTUREACCESS_TARGET,
		this->frect.w,
		this->frect.h
	);
	if (!_p_texture) {
		Logger::log(ERROR, "SDL_CreateTexture", SDL_GetError());
	} else
		Logger::log(DEBUG, "SDL_CreateTexture - OK");

	SDL_SetTextureBlendMode(_p_texture, SDL_BLENDMODE_BLEND);

	// Switch renderer target to menuTexture
	SDL_SetRenderTarget(p_renderer, _p_texture);
	// Clear it with transparent background
	// SDL_SetRenderDrawBlendMode(p_renderer, SDL_BLENDMODE_NONE);
	SDL_SetRenderDrawColor(p_renderer, bg_color.rgba.r, bg_color.rgba.g, bg_color.rgba.b, bg_color.rgba.a);
	SDL_RenderFillRect(p_renderer, nullptr);
	
	// Draw text items into this->p_texture
	this->text_frect.x = MENU_HORIZONTAL_PADDING;
	SDL_RenderTexture(p_renderer, _p_text_texture, nullptr, &this->text_frect);
	SDL_DestroyTexture(_p_text_texture);

	// Switch back to default target (the window)
	SDL_SetRenderTarget(p_renderer, nullptr);

	return _p_texture;
}

SDL_Texture* Menu::createTextTexture(TTF_Font* p_font, Color& f_color) {
	SDL_Texture* _p_texture;

	// Render text into a surface (CPU memory)
	SDL_Color color = { f_color.rgba.r, f_color.rgba.g, f_color.rgba.b, f_color.rgba.a };
	SDL_Surface* p_surface = TTF_RenderText_Solid(p_font, this->title.c_str(), 0, color);
	if (!p_surface) {
		Logger::log(ERROR, "TTF_RenderText_Solid", SDL_GetError());
	} else
		Logger::log(DEBUG, "TTF_RenderText_Solid - OK");

	// Convert surface → texture (GPU memory)
	_p_texture = SDL_CreateTextureFromSurface(p_renderer, p_surface);
	SDL_DestroySurface(p_surface);
	if (!_p_texture) {
		Logger::log(ERROR, "SDL_CreateTextureFromSurface", SDL_GetError());
	} else
		Logger::log(DEBUG, "SDL_CreateTextureFromSurface - OK");
	SDL_SetTextureBlendMode(_p_texture, SDL_BLENDMODE_BLEND);

	// Query texture size
	text_frect.x = text_frect.y = text_frect.w = text_frect.h = 0;
	SDL_GetTextureSize(_p_texture, &text_frect.w, &text_frect.h);

	this->frect.w = text_frect.w + MENU_HORIZONTAL_PADDING * 2;
	this->frect.h = text_frect.h + MENU_VERTICAL_PADDING * 2;

	return _p_texture;
}

void Menu::add(Menu* p_menu) {
	this->menu.push_back(p_menu);
}

SDL_FRect* Menu::getFRectPtr() {
	return &this->frect;
}

void Menu::setMaxW() {
	float max_w = 0;
	Menu* p_menu;
	std::vector<Menu*>::iterator it = this->menu.begin();
	for (; it != this->menu.end(); ++it) {
		p_menu = *it;
		if (p_menu->getFRectPtr()->w > max_w)
			max_w = p_menu->getFRectPtr()->w;
	}
	it = this->menu.begin();
	for (; it != this->menu.end(); ++it) {
		p_menu = *it;
		p_menu->getFRectPtr()->w = max_w;
		p_menu->createTextures();
	}
}

bool Menu::draw() {
	SDL_Texture* p_tmpTexture ;
	if (this->checkFlag(FLAG_MENU_SELECTED))
		p_tmpTexture = this->p_texture_select;
	else
		p_tmpTexture = this->p_texture;
	if (p_tmpTexture)
		SDL_RenderTexture(this->p_renderer, p_tmpTexture, nullptr, &this->frect);
	if (this->isSelected())
		this->drawSubmenu();
	return true;
}

bool Menu::hide() {
	Logger::log(DEBUG, "Menu hide", this->title);
	this->unsetFlag(FLAG_MENU_VISIBLE);
	this->unselect();
	return true;
}

void Menu::drawSubmenu() {
	Menu* p_menu;
	std::vector<Menu*>::iterator it = this->menu.begin();
	for (; it != this->menu.end(); ++it) {
		p_menu = *it;
		p_menu->visible(true);
		p_menu->draw();
	}
}

void Menu::hideSubmenu() {
	Logger::log(DEBUG, "Menu hide submenu", this->title);
	Menu* p_menu;
	std::vector<Menu*>::iterator it = this->menu.begin();
	for (; it != this->menu.end(); ++it) {
		p_menu = *it;
		p_menu->hide();
	}
}

bool Menu::click(SDL_FPoint* p_fpoint) {
	Logger::log(DEBUG, "Menu click check", this->title);
	Menu* p_menu, * tmp_p_menu;
	std::vector<Menu*>::iterator it = this->menu.begin();
	for (; it != this->menu.end(); ++it) {
		p_menu = *it;
		if (p_menu->isVisible()) {
			if (SDL_PointInRectFloat(p_fpoint, p_menu->getFRectPtr())) {
				if (p_menu->checkFlag(FLAG_MENU_ITEM) && p_menu->checkF()) {
					p_menu->F(p_menu->ptrFArg);
					return false;
				}

				if (p_menu->isSelected())
					p_menu->unselect();
				else {
					Logger::log(DEBUG, "Menu click", p_menu->title);
					tmp_p_menu = p_menu->p_parent->getSelectedSubmenu();
					if (tmp_p_menu) {
						Logger::log(DEBUG, "Menu unselect", tmp_p_menu->title);
						tmp_p_menu->unselect();
					}
					p_menu->select();
				}
				return true;

			} else {
				if (!p_menu->checkFlag(FLAG_MENU_ITEM))
					if (p_menu->click(p_fpoint))
						return true;
			}
		}
	}
	return false;
}

bool Menu::checkF() {
	if (this->F)
		return true;
	return false;
}

void Menu::visible(bool b) {
	if (b)
		this->setFlag(FLAG_MENU_VISIBLE);
	else {
		this->unsetFlag(FLAG_MENU_VISIBLE);
		this->hideSubmenu();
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

void Menu::select() {
	this->setFlag(FLAG_MENU_SELECTED);
	this->drawSubmenu();
}

void Menu::unselect() {
	this->unsetFlag(FLAG_MENU_SELECTED);
	this->hideSubmenu();
}

Menu* Menu::getSelectedSubmenu() {
	Menu* p_menu;
	std::vector<Menu*>::iterator it = this->menu.begin();
	for (; it != this->menu.end(); ++it) {
		p_menu = *it;
		if (p_menu->isSelected())
			return p_menu;
	}
	return nullptr;
}

bool Menu::isSelected() {
	return this->flags & FLAG_MENU_SELECTED;
}

void Menu::reset() {
	Menu* tmp_p_menu = this->getSelectedSubmenu();
	if (tmp_p_menu) {
		Logger::log(DEBUG, "Menu unselect", tmp_p_menu->title);
		tmp_p_menu->unselect();
	}
}
