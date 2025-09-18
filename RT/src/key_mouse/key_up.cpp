#include "key_mouse.hpp"
#include "app_window.hpp"

void ctrl_m(AppWindow& appWin) {
	appWin.p_main_menu->toggling();
}

void ctrl_b(AppWindow& appWin) {
	appWin.toggleFlag(AW_SHOW_BG);
}

void esc(AppWindow& appWin) {
	if (appWin.p_main_menu->isVisible())
		appWin.p_main_menu->toggling();
	else
		AppWindow::running = false;
}

void key_up_handler(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL)
		switch (e.key.scancode)
		{
		case SDL_SCANCODE_M:
				ctrl_m(appWin);
			break;
		case SDL_SCANCODE_B:
				ctrl_b(appWin);
			break;
		case SDL_SCANCODE_ESCAPE:
			break;
		default:
			break;
		}
	else
		switch (e.key.scancode)
		{
		case SDL_SCANCODE_M:
			break;
		case SDL_SCANCODE_ESCAPE:
				esc(appWin);
			break;
		default:
			break;
		}
}
