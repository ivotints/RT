#include "main_menu.hpp"
#include "sub_menu.hpp"
#include "logger.hpp"


MainMenu::MainMenu(AppWindow* _appWin) : appWin(_appWin)
{}

MainMenu::~MainMenu()
{
	Logger::log(DEBUG, "Delete Menu");
	std::vector<SubMenu*>::iterator it = this->menus.begin();
	for (; it != this->menus.end(); ++it) {
		delete *it;
		*it = NULL;
	}	
}

bool MainMenu::draw() {
	return true;
}

bool MainMenu::create() {
	SubMenu* p_subMenu;
	// MenuItem* p_menuItem;

	p_subMenu = new SubMenu("File", true);
	this->menus.push_back(p_subMenu);

	p_subMenu->addItem(new MenuItem("Open ...", NULL));
	p_subMenu->addItem(new MenuItem("Save ...", NULL));
	p_subMenu->addItem(new MenuItem("Exit", NULL));
	return true;
}