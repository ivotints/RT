#include <vector>
#include <cfloat>
#include "logger.hpp"
#include "key_mouse.hpp"
#include "app_window.hpp"
#include "menu.hpp"

void ctrl_right_clik(AppWindow& appWin) {
	appWin.p_main_menu->toggling();
}

void left_clik(AppWindow& appWin, SDL_Event& e) {
	SDL_FPoint fpoint = { e.button.x, e.button.y };
	appWin.p_main_menu->click(&fpoint);
}

void mouse_up_handler(AppWindow& appWin, SDL_Event& e) {
	SDL_Keymod mod = SDL_GetModState();
	if (mod & SDL_KMOD_CTRL)
		switch (e.button.button)
		{
		case SDL_BUTTON_RIGHT:
				ctrl_right_clik(appWin);
			break;
		case SDL_BUTTON_LEFT:
			break;
		default:
			break;
		}
	else
		switch (e.button.button)
		{
		case SDL_BUTTON_RIGHT:
			break;
		case SDL_BUTTON_LEFT:
				left_clik(appWin, e);
			break;
		default:
			break;
		}
}

void mouse_wheel(AppWindow& appWin, SDL_Event& e) {
	// направление и величина прокрутки
	// обычно y > 0 = вверх, y < 0 = вниз
	float new_angle = appWin.getActiveCamera()->fovY - (e.wheel.y * .25f);
	if (new_angle < .5f)
		appWin.getActiveCamera()->fovY = .5f;
	else if (new_angle > 179.5f)
		appWin.getActiveCamera()->fovY = 179.5f;
	else
		appWin.getActiveCamera()->fovY = new_angle;
	std::cout << "fovY: " << new_angle << std::endl;
	// appWin.getActiveCamera()->setFlag(CHANGED);
}
