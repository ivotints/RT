#include "key_mouse.hpp"
#include "app_window.hpp"

void right_clik(AppWindow& appWin) {
	appWin.togglingMenu();
}

void mouse_handler(AppWindow& appWin, SDL_Event& e) {
	SDL_Keymod mod = SDL_GetModState();
	if (mod & KMOD_CTRL)
		switch (e.button.button)
		{
		case SDL_BUTTON_RIGHT:
				right_clik(appWin);
			break;
		default:
			break;
		}
}
