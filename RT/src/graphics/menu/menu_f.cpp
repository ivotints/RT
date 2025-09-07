#include "menu_f.hpp"
#include "app_window.hpp"

bool m_exit(void * ptr) {
	(void)ptr;
	AppWindow::running = false;
	return true;
}
