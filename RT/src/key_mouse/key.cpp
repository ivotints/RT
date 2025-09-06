#include "key_mouse.hpp"
#include "app_window.hpp"

void ctrl_m(AppWindow& appWin) {
	appWin.togglingMenu();
}

void key_handler(AppWindow& appWin, SDL_Event& e) {
	if (e.key.keysym.mod & KMOD_CTRL)
		switch (e.key.keysym.scancode)
		{
		case SDL_SCANCODE_M:
				ctrl_m(appWin);
			break;
		default:
			break;
		}
}
