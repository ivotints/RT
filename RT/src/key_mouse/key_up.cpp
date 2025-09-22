#include "key_mouse.hpp"
#include "app_window.hpp"

void m(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL)
		appWin.p_main_menu->toggling();
}

void b(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL)
		appWin.toggleFlag(AW_SHOW_BG);
}

void i(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL)
		appWin.toggleFlag(AW_SHOW_INFO);
}

void esc(AppWindow& appWin, SDL_Event& e) {
	(void)appWin;
	(void)e;
	AppWindow::running = false;
}

void key_up_handler(AppWindow& appWin, SDL_Event& e) {
	switch (e.key.scancode)
	{
	case SDL_SCANCODE_B:
			b(appWin, e);
		break;
	case SDL_SCANCODE_M:
			m(appWin, e);
		break;
	case SDL_SCANCODE_I:
			i(appWin, e);
		break;
	case SDL_SCANCODE_ESCAPE:
			esc(appWin, e);
		break;
	default:
		break;
	}
}
