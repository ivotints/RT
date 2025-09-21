#include "key_mouse.hpp"
#include "app_window.hpp"

void rigth(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		appWin.p_world->shapes[appWin.getActiveShape()]->Rotate(appWin.p_world->shapes[appWin.getActiveShape()]->basis.k, ANGLE);
	else if (e.key.mod & SDL_KMOD_CTRL)
		appWin.p_world->shapes[appWin.getActiveShape()]->Rotate(appWin.p_world->shapes[appWin.getActiveShape()]->basis.j, ANGLE);
	else if (e.key.mod & SDL_KMOD_SHIFT)
		appWin.p_world->shapes[appWin.getActiveShape()]->Rotate(Vector4(0.f, 0.f, 1.f, 0.f), ANGLE);
	else
		appWin.p_world->shapes[appWin.getActiveShape()]->Rotate(Vector4(0.f, 1.f, 0.f, 0.f), ANGLE);
}

void left(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		appWin.p_world->shapes[appWin.getActiveShape()]->Rotate(appWin.p_world->shapes[appWin.getActiveShape()]->basis.k, -ANGLE);
	else if (e.key.mod & SDL_KMOD_CTRL)
		appWin.p_world->shapes[appWin.getActiveShape()]->Rotate(appWin.p_world->shapes[appWin.getActiveShape()]->basis.j, -ANGLE);
	else if (e.key.mod & SDL_KMOD_SHIFT)
		appWin.p_world->shapes[appWin.getActiveShape()]->Rotate(Vector4(0.f, 0.f, 1.f, 0.f), -ANGLE);
	else
		appWin.p_world->shapes[appWin.getActiveShape()]->Rotate(Vector4(0.f, 1.f, 0.f, 0.f), -ANGLE);
}

void up(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL)
		appWin.p_world->shapes[appWin.getActiveShape()]->Rotate(appWin.p_world->shapes[appWin.getActiveShape()]->basis.i, ANGLE);
	else
		appWin.p_world->shapes[appWin.getActiveShape()]->Rotate(Vector4(1.f, 0.f, 0.f, 0.f), ANGLE);
}

void down(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL)
		appWin.p_world->shapes[appWin.getActiveShape()]->Rotate(appWin.p_world->shapes[appWin.getActiveShape()]->basis.i, -ANGLE);
	else
		appWin.p_world->shapes[appWin.getActiveShape()]->Rotate(Vector4(1.f, 0.f, 0.f, 0.f), -ANGLE);
}

void d(AppWindow& appWin, SDL_Event& e) {
	(void)e;
	appWin.p_world->cameras[appWin.getActiveCamera()]->basis.coord.x += 5;
	appWin.p_world->cameras[appWin.getActiveCamera()]->setFlag(CHANGED);
}

void a(AppWindow& appWin, SDL_Event& e) {
	(void)e;
	appWin.p_world->cameras[appWin.getActiveCamera()]->basis.coord.x -= 5;
	appWin.p_world->cameras[appWin.getActiveCamera()]->setFlag(CHANGED);
}

void w(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_SHIFT)
		appWin.p_world->cameras[appWin.getActiveCamera()]->basis.coord.y -= 5;
	else
		appWin.p_world->cameras[appWin.getActiveCamera()]->basis.coord.z += 5;
	appWin.p_world->cameras[appWin.getActiveCamera()]->setFlag(CHANGED);
}

void s(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_SHIFT)
		appWin.p_world->cameras[appWin.getActiveCamera()]->basis.coord.y += 5;
	else
		appWin.p_world->cameras[appWin.getActiveCamera()]->basis.coord.z -= 5;
	appWin.p_world->cameras[appWin.getActiveCamera()]->setFlag(CHANGED);
}

void key_down_handler(AppWindow& appWin, SDL_Event& e) {
	switch (e.key.scancode)
	{
	case SDL_SCANCODE_RIGHT:
			rigth(appWin, e);
		break;
	case SDL_SCANCODE_LEFT:
			left(appWin, e);
		break;
	case SDL_SCANCODE_UP:
			up(appWin, e);
		break;
	case SDL_SCANCODE_D:
			d(appWin, e);
		break;
	case SDL_SCANCODE_A:
			a(appWin, e);
		break;
	case SDL_SCANCODE_W:
			w(appWin, e);
		break;
	case SDL_SCANCODE_S:
			s(appWin, e);
		break;
	case SDL_SCANCODE_DOWN:
			down(appWin, e);
		break;
	default:
		break;
	}
}
