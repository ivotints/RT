#include "graphics.hpp"
#include "menu_f.hpp"

bool m_exit(AppWindow* appWin) {
	(void)appWin;
	AppWindow::running = false;
	return true;
}

bool m_save_png(AppWindow* appWin) {
	appWin->setFlag(AW_SHOW_FSAVE);
	return true;
}
