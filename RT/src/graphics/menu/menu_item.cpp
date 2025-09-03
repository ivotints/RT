#include "menu_item.hpp"
#include "sub_menu.hpp"
#include "logger.hpp"

MenuItem::MenuItem(std::string _title, TTF_Font* _font, bool (*_F)()) : title(_title), font(_font), F(_F)
{
	Logger::log(DEBUG, "Create MenuItem");
}

MenuItem::~MenuItem()
{
	Logger::log(DEBUG, "Delete MenuItem");
	if (this->p_subMenu)  {
		delete (SubMenu*)this->p_subMenu;
	}
}
