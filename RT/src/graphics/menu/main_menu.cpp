#include "main_menu.hpp"
#include "sub_menu.hpp"
#include "logger.hpp"
#include "menu_f.hpp"
#include "app_window.hpp"

MainMenu::MainMenu()
{}

MainMenu::~MainMenu()
{
	Logger::log(DEBUG, "Delete Menu");
	std::vector<SubMenu*>::iterator it = this->menus.begin();
	for (; it != this->menus.end(); ++it) {
		delete *it;
		*it = NULL;
	}
	if (this->font)
		 TTF_CloseFont(this->font);
	if (this->p_surface)
		 SDL_FreeSurface(this->p_surface);
}

bool MainMenu::draw() {
	return true;
}

bool MainMenu::create(AppWindow* _p_appWin) {
	this->p_appWin = _p_appWin;
	this->font = TTF_OpenFont("./assets/ubuntu.mono.ttf", 16); // font size = 16px
	if (!this->font) {
    	Logger::log(ERROR, "Can't open ubuntu.mono.ttf:");
		Logger::log(ERROR, TTF_GetError());
		SDL_Log("TTF_OpenFont failed: %s", TTF_GetError());
    	return false;
	} else
		Logger::log(DEBUG, "Open ubuntu.mono.ttf");

	// Render text into a surface (CPU memory)
    SDL_Color white = {255, 255, 255, 255};
    this->p_surface = TTF_RenderText_Solid(font, M_FILE, white);
    if (!this->p_surface) {
		Logger::log(ERROR, "TTF_RenderText_Solid: ");
		Logger::log(ERROR, TTF_GetError());
        return false;
    } else
		Logger::log(DEBUG, "TTF_RenderText_Solid - OK");

    // Convert surface → texture (GPU memory)
    SDL_Texture* textTexture = SDL_CreateTextureFromSurface(this->p_appWin->p_renderer, this->p_surface);
    // SDL_FreeSurface(textSurface);

	// Query texture size
    int textW = 0, textH = 0;
    SDL_QueryTexture(textTexture, nullptr, nullptr, &textW, &textH);
    this->rect = {0, 0, 1000, textH};

	

	SubMenu* p_subMenu;

	p_subMenu = new SubMenu(M_FILE, this->font, true);
	this->menus.push_back(p_subMenu);

	p_subMenu->addItem(new MenuItem("Open ...", this->font, NULL));
	p_subMenu->addItem(new MenuItem("Save ...", this->font, NULL));
	p_subMenu->addItem(new MenuItem("Exit", this->font, &m_exit));

	p_subMenu = new SubMenu("Help", this->font, true);
	this->menus.push_back(p_subMenu);

	p_subMenu->addItem(new MenuItem("Version", this->font, NULL));
	p_subMenu->addItem(new MenuItem("About", this->font, NULL));
	return true;
}

