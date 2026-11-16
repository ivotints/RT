#include "key_mouse.hpp"
#include "app_window.hpp"
#include "files.hpp"

// void key_f1(AppWindow& appWin, SDL_Event& e) {
// 	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
// 		;
// 	else if (e.key.mod & SDL_KMOD_CTRL)
// 		;
// 	else if (e.key.mod & SDL_KMOD_SHIFT)
// 		;
// 	else
// 		appWin.toggleFlag(AW_SHOW_RT);
// }

void key_f2(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		;
	else if (e.key.mod & SDL_KMOD_CTRL)
		;
	else if (e.key.mod & SDL_KMOD_SHIFT)
		;
	else
		appWin.toggleFlag(AW_SHOW_RT);
}

void key_f3(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		;
	else if (e.key.mod & SDL_KMOD_CTRL)
		;
	else if (e.key.mod & SDL_KMOD_SHIFT)
		;
	else
		appWin.toggleFlag(AW_SHOW_MESH);
}

void key_f12(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		;
	else if (e.key.mod & SDL_KMOD_CTRL)
		;
	else if (e.key.mod & SDL_KMOD_SHIFT)
		;
	else {
		const char default_location[] = "~/Pictures";
		SDL_ShowSaveFileDialog(saveCallback, &appWin, appWin.p_window, filters_png, SDL_arraysize(filters_png), default_location);
	}
}

void key_1(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		;
	else if (e.key.mod & SDL_KMOD_CTRL)
		;
	else if (e.key.mod & SDL_KMOD_SHIFT)
		;
	else
		appWin.toggleFlag(DRAW_TLAS);
}

void key_2(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		;
	else if (e.key.mod & SDL_KMOD_CTRL)
		;
	else if (e.key.mod & SDL_KMOD_SHIFT)
		;
	else {
		if (appWin.getActiveShape())
			appWin.getActiveShape()->toggleFlag(DRAW_BLAS);
	}
}

// void key_m(AppWindow& appWin, SDL_Event& e) {
// 	if (e.key.mod & SDL_KMOD_CTRL)	// menu
// 		appWin.p_main_menu->toggling();
// }

void key_b(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL) 	// backgroud
		appWin.toggleFlag(AW_SHOW_BG);
}

// void key_i(AppWindow& appWin, SDL_Event& e) {
// 	if (e.key.mod & SDL_KMOD_CTRL)	// object info
// 		appWin.toggleFlag(AW_SHOW_INFO);
// }

void key_t_(AppWindow& appWin, SDL_Event& e) { // "key_t" is a type {aka ‘int’} so name is key_t_
	if (e.key.mod & SDL_KMOD_CTRL)	// draw active object - verteces or triangles
		appWin.getActiveShape()->toggleFlag(DRAW_TRIANGLE);
}

void key_n(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL)	// active object - draw normals
		appWin.getActiveShape()->toggleFlag(DRAW_NORMAL);
}

void key_r(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL) {	// reset active object
		// appWin.getActiveShape()->resetFlag(ALL_FLAGS);
		// appWin.getActiveShape()->setFlag(DRAW_TRIANGLE);
		appWin.rtObjects();
	}
}

void key_p(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL) {	// show only one element of BLAS
		appWin.getActiveShape()->toggleFlag(DRAW_PART_BLAS);
		if (appWin.getActiveShape()->isFlagSet(DRAW_PART_BLAS))
			Logger::log(INFO, "Current BLAS elevmet index", appWin.blas_index);
	}
}

void esc(AppWindow& appWin, SDL_Event& e) {
	(void)appWin;
	(void)e;
	AppWindow::running = false;
}

void key_up_handler(AppWindow& appWin, SDL_Event& e) {
	switch (e.key.scancode)
	{
	case SDL_SCANCODE_F2:
			key_f2(appWin, e);
		break;
	case SDL_SCANCODE_F3:
			key_f3(appWin, e);
		break;
	case SDL_SCANCODE_F12:
			key_f12(appWin, e);
		break;
	case SDL_SCANCODE_1:
			key_1(appWin, e);
		break;
	case SDL_SCANCODE_2:
			key_2(appWin, e);
		break;
	case SDL_SCANCODE_B:
			key_b(appWin, e);
		break;
	case SDL_SCANCODE_M:
		break;
	// case SDL_SCANCODE_I:
	// 		key_i(appWin, e);
	// 	break;
	case SDL_SCANCODE_T:
			key_t_(appWin, e);
		break;
	case SDL_SCANCODE_N:
			key_n(appWin, e);
		break;
	case SDL_SCANCODE_R:
			key_r(appWin, e);
		break;
	case SDL_SCANCODE_P:
			key_p(appWin, e);
		break;
	case SDL_SCANCODE_ESCAPE:
			esc(appWin, e);
		break;
	default:
		break;
	}
}
