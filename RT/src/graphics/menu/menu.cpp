#include <iterator>
#include "logger.hpp"
#include "graphics.hpp"
#include "menu.hpp"
#include "app_window.hpp"

Menu::Menu() : title(".")
{
	Logger::log(DEBUG, "Create Menu", "MainMenu");
	this->flags = FLAG_MENU_MAIN | FLAG_MENU_VISIBLE | FLAG_MENU_SELECTED;
	this->rect.x = this->rect.y = this->rect.w = this->rect.h = 0;
	this->F = nullptr;
}

Menu::Menu(Menu* _p_parent, const std::string& _title, SDL_Renderer* _p_renderer, SDL_Rect _rect, TTF_Font* p_font, Uint8 _flags, bool (*_F)(void*)) :
	p_parent(_p_parent), title(_title), p_renderer(_p_renderer), rect(_rect), flags(_flags), F(_F)
{
	Logger::log(DEBUG, "Create Menu", _title);
	RGBA f_color;
	f_color.RGBA = MENU_FONT_COLOR;
	this->p_texture_text = this->createTextTexture(p_font, f_color);
	f_color.RGBA = MENU_FONT_COLOR_CLICK;
	this->p_texture_select_text = this->createTextTexture(p_font, f_color);
	if(this->checkFlag(FLAG_MENU_HORIZONTAL))
		this->createTextures();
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

bool Menu::createTextures() {
	RGBA bg_color;
	bg_color.RGBA = MENU_BG_COLOR;
	this->p_texture = this->createTexture(this->p_texture_text, bg_color);
	bg_color.RGBA = MENU_BG_COLOR_CLICK;
	this->p_texture_select = this->createTexture(this->p_texture_select_text, bg_color);
	return true;
}

SDL_Texture* Menu::createTexture(SDL_Texture* _p_text_texture, RGBA& bg_color) {
	SDL_Texture* _p_texture;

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
	// SDL_SetRenderDrawBlendMode(p_renderer, SDL_BLENDMODE_NONE);
	SDL_SetRenderDrawColor( p_renderer, bg_color.ABGR_4[3], bg_color.ABGR_4[2], bg_color.ABGR_4[1], bg_color.ABGR_4[0] );
	SDL_RenderFillRect(p_renderer, nullptr);
	
	// Draw text items into this->p_texture
	this->text_rect.x = MENU_HORIZONTAL_PADDING;
	SDL_RenderCopy(p_renderer, _p_text_texture, nullptr, &this->text_rect);
	SDL_DestroyTexture( _p_text_texture );

	// Switch back to default target (the window)
	SDL_SetRenderTarget(p_renderer, nullptr);

	return _p_texture;
}

SDL_Texture* Menu::createTextTexture(TTF_Font* p_font, RGBA& f_color) {
	SDL_Texture* _p_texture;

	// Render text into a surface (CPU memory)
	SDL_Color color = { f_color.ABGR_4[3], f_color.ABGR_4[2], f_color.ABGR_4[1], f_color.ABGR_4[0] };
	SDL_Surface* p_surface = TTF_RenderText_Solid(p_font, this->title.c_str(), color);
	if (!p_surface) {
		Logger::log(ERROR, "TTF_RenderText_Solid", SDL_GetError());
	} else
		Logger::log(DEBUG, "TTF_RenderText_Solid - OK");

	// Convert surface → texture (GPU memory)
	_p_texture = SDL_CreateTextureFromSurface(p_renderer, p_surface);
	SDL_FreeSurface(p_surface);
	if (!_p_texture) {
		Logger::log(ERROR, "SDL_CreateTextureFromSurface", SDL_GetError());
	} else
		Logger::log(DEBUG, "SDL_CreateTextureFromSurface - OK");
	SDL_SetTextureBlendMode(_p_texture, SDL_BLENDMODE_BLEND);

	// Query texture size
	text_rect.x = text_rect.y = text_rect.w = text_rect.h = 0;
	SDL_QueryTexture(_p_texture, nullptr, nullptr, &text_rect.w, &text_rect.h);

	this->rect.w = text_rect.w + MENU_HORIZONTAL_PADDING * 2;
	this->rect.h = text_rect.h + MENU_VERTICAL_PADDING * 2;

	return _p_texture;
}

void Menu::add(Menu* p_menu) {
	this->menu.push_back(p_menu);
}

SDL_Rect* Menu::getRectPtr() {
	return &this->rect;
}

void Menu::setMaxW() {
	int max_w = 0;
	Menu* p_menu;
	std::vector<Menu*>::iterator it = this->menu.begin();
	for (; it != this->menu.end(); ++it) {
		p_menu = *it;
		if (p_menu->getRectPtr()->w > max_w)
			max_w = p_menu->getRectPtr()->w;
	}
	it = this->menu.begin();
	for (; it != this->menu.end(); ++it) {
		p_menu = *it;
		p_menu->getRectPtr()->w = max_w;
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
		SDL_RenderCopy(this->p_renderer, p_tmpTexture, nullptr, &this->rect);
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

bool Menu::click(SDL_Point* p_point) {
	Logger::log(DEBUG, "Menu click check", this->title);
	Menu* p_menu, * tmp_p_menu;
	std::vector<Menu*>::iterator it = this->menu.begin();
	for (; it != this->menu.end(); ++it) {
		p_menu = *it;
		if (p_menu->isVisible()) {
			if (SDL_PointInRect(p_point, p_menu->getRectPtr())) {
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
					if (p_menu->checkFlag(FLAG_MENU_ITEM) && p_menu->checkF())
						p_menu->F(nullptr);
				}
				return true;
			} else {
				if (!p_menu->checkFlag(FLAG_MENU_ITEM))
					if (p_menu->click(p_point))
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
		if ( p_menu->isSelected() )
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
