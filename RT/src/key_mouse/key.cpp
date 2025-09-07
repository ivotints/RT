#include "key_mouse.hpp"
#include "app_window.hpp"

void ctrl_m(AppWindow& appWin) {
	appWin.main_menu.toggling();
}

void esc(AppWindow& appWin) {
	if (appWin.main_menu.isVisible())
		appWin.main_menu.toggling();
	else
		AppWindow::running = false;
}

void key_handler(AppWindow& appWin, SDL_Event& e) {
	if (e.key.keysym.mod & KMOD_CTRL)
		switch (e.key.keysym.scancode)
		{
		case SDL_SCANCODE_M:
				ctrl_m(appWin);
			break;
		case SDL_SCANCODE_ESCAPE:
			break;
		default:
			break;
		}
	else
		switch (e.key.keysym.scancode)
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
