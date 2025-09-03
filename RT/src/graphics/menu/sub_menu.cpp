#include <iterator>
#include "sub_menu.hpp"
#include "logger.hpp"

SubMenu::SubMenu(std::string _title, bool _main) : title(_title), main(_main)
{
	Logger::log(DEBUG, "Create Menu");
}

SubMenu::~SubMenu()
{
	Logger::log(DEBUG, "Delete Menu");
	std::vector<MenuItem*>::iterator it = this->items.begin();
	for (; it != this->items.end(); ++it) {
		delete *it;
		*it = NULL;
	}
}

bool SubMenu::addItem(MenuItem* p_menuItem) {
	this->items.push_back(p_menuItem);
	return true;
}
