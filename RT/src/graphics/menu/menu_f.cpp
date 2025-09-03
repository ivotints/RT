#include "menu_f.hpp"
#include "app_window.hpp"

bool m_exit() {
	AppWindow::running = false;
	return true;
}
