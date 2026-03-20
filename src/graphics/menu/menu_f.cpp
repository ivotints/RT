#include "graphics.hpp"
#include "menu_f.hpp"

bool m_exit(void* p) {
	(void)p;
	AppWindow::running = false;
	return true;
}

bool m_save(void* pAppWin) {
	((AppWindow*)pAppWin)->setFlag(AW_SHOW_FSAVE);
	return true;
}
