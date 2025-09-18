#include "key_mouse.hpp"
#include "app_window.hpp"

void shift_rigth(AppWindow& appWin) {
	appWin.p_world->shapes[appWin.setActiveShape()]->RotateZ(ANGLE);
}

void rigth(AppWindow& appWin) {
	appWin.p_world->shapes[appWin.setActiveShape()]->RotateY(ANGLE);
}

void shift_left(AppWindow& appWin) {
	appWin.p_world->shapes[appWin.setActiveShape()]->RotateZ(-ANGLE);
}

void left(AppWindow& appWin) {
	appWin.p_world->shapes[appWin.setActiveShape()]->RotateY(-ANGLE);
}

void up(AppWindow& appWin) {
	appWin.p_world->shapes[appWin.setActiveShape()]->RotateX(ANGLE);
}

void down(AppWindow& appWin) {
	appWin.p_world->shapes[appWin.setActiveShape()]->RotateX(-ANGLE);
}

void key_down_handler(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL)
		switch (e.key.scancode)
		{
		default:
			break;
		}
	else if (e.key.mod & SDL_KMOD_SHIFT)
		switch (e.key.scancode)
		{
		case SDL_SCANCODE_RIGHT:
				shift_rigth(appWin);
			break;
		case SDL_SCANCODE_LEFT:
				shift_left(appWin);
			break;
		case SDL_SCANCODE_UP:
			break;
		case SDL_SCANCODE_DOWN:
			break;
		default:
			break;
		}
	else
		switch (e.key.scancode)
		{
		case SDL_SCANCODE_RIGHT:
				rigth(appWin);
			break;
		case SDL_SCANCODE_LEFT:
				left(appWin);
			break;
		case SDL_SCANCODE_UP:
				up(appWin);
			break;
		case SDL_SCANCODE_DOWN:
				down(appWin);
			break;
		default:
			break;
		}
}
