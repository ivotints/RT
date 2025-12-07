#include "key_mouse.hpp"
#include "app_window.hpp"

// Object
void rigth(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		;
	else if (e.key.mod & SDL_KMOD_CTRL)
		appWin.getActiveShape()->basis.coord.x += STEP;
	else if (e.key.mod & SDL_KMOD_SHIFT)
		appWin.getActiveShape()->Rotate(appWin.getActiveShape()->basis.k, ANGLE);
	else
		appWin.getActiveShape()->Rotate(appWin.getActiveShape()->basis.j, ANGLE);
	appWin.getActiveShape()->setFlag(CHANGED);
}

void left(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		;
	else if (e.key.mod & SDL_KMOD_CTRL)
		appWin.getActiveShape()->basis.coord.x -= STEP;
	else if (e.key.mod & SDL_KMOD_SHIFT)
		appWin.getActiveShape()->Rotate(appWin.getActiveShape()->basis.k, -ANGLE);
	else
		appWin.getActiveShape()->Rotate(appWin.getActiveShape()->basis.j, -ANGLE);
	appWin.getActiveShape()->setFlag(CHANGED);
}

void up(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		appWin.getActiveShape()->basis.coord.z += STEP;
	else if (e.key.mod & SDL_KMOD_CTRL)
		appWin.getActiveShape()->basis.coord.y += STEP;
	else if (e.key.mod & SDL_KMOD_SHIFT)
		;
	else
		appWin.getActiveShape()->Rotate(appWin.getActiveShape()->basis.i, ANGLE);
	appWin.getActiveShape()->setFlag(CHANGED);
}

void down(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		appWin.getActiveShape()->basis.coord.z -= STEP;
	else if (e.key.mod & SDL_KMOD_CTRL)
		appWin.getActiveShape()->basis.coord.y -= STEP;
	else if (e.key.mod & SDL_KMOD_SHIFT)
		;
	else
		appWin.getActiveShape()->Rotate(appWin.getActiveShape()->basis.i, -ANGLE);
	appWin.getActiveShape()->setFlag(CHANGED);
}

// Camera
void d(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		appWin.getActiveCamera()->Rotate(appWin.getActiveCamera()->basis.k, ANGLE);
	else if (e.key.mod & SDL_KMOD_CTRL)
		appWin.getActiveCamera()->Rotate(appWin.getActiveCamera()->basis.j, -ANGLE);
	else if (e.key.mod & SDL_KMOD_SHIFT)
		;
	else
		appWin.getActiveCamera()->basis.coord.x -= STEP;
		// appWin.getActiveCamera()->moveRight(appWin.dt);
	appWin.getActiveCamera()->setFlag(CHANGED);
}

void a(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		appWin.getActiveCamera()->Rotate(appWin.getActiveCamera()->basis.k, -ANGLE);
	else if (e.key.mod & SDL_KMOD_CTRL)
		appWin.getActiveCamera()->Rotate(appWin.getActiveCamera()->basis.j, ANGLE);
	else if (e.key.mod & SDL_KMOD_SHIFT)
		;
	else 
		appWin.getActiveCamera()->basis.coord.x += STEP;
		// appWin.getActiveCamera()->moveLeft(appWin.dt);
	appWin.getActiveCamera()->setFlag(CHANGED);
}

void w(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		;
	else if (e.key.mod & SDL_KMOD_CTRL)
		appWin.getActiveCamera()->Rotate(appWin.getActiveCamera()->basis.i, -ANGLE);
	else if (e.key.mod & SDL_KMOD_SHIFT)
		appWin.getActiveCamera()->basis.coord.y += STEP;
	else
		appWin.getActiveCamera()->basis.coord.z += STEP;
		// appWin.getActiveCamera()->moveForward(appWin.dt);
	appWin.getActiveCamera()->setFlag(CHANGED);
}

void s(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		;
	else if (e.key.mod & SDL_KMOD_CTRL)
		appWin.getActiveCamera()->Rotate(appWin.getActiveCamera()->basis.i, ANGLE);
	else if (e.key.mod & SDL_KMOD_SHIFT)
		appWin.getActiveCamera()->basis.coord.y -= STEP;
	else
		appWin.getActiveCamera()->basis.coord.z -= STEP;
		// appWin.getActiveCamera()->moveBackward(appWin.dt);
	appWin.getActiveCamera()->setFlag(CHANGED);
}

void tab(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		appWin.setActiveCamera(-1);
	else if (e.key.mod & SDL_KMOD_CTRL)
		appWin.setActiveCamera(1);
	else if (e.key.mod & SDL_KMOD_SHIFT)
		appWin.setActiveShape(-1);
	else
		appWin.setActiveShape(1);
	appWin.getActiveCamera()->setFlag(CHANGED);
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
	case SDL_SCANCODE_DOWN:
			down(appWin, e);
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
	case SDL_SCANCODE_TAB:
			tab(appWin, e);
		break;
	default:
		break;
	}
}
