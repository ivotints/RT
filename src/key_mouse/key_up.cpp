#include "key_mouse.hpp"
#include "app_window.hpp"
#include "files.hpp"
#include <string>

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

void key_f1(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & (SDL_KMOD_CTRL | SDL_KMOD_SHIFT))
		return;

	const char* basePath = SDL_GetBasePath();
	if (!basePath) {
		Logger::log(ERROR, "Failed to get executable directory", SDL_GetError());
		return;
	}

	const std::string filename = std::string(basePath) + "render.png";
	if (saveFramebufferPNG(appWin, filename.c_str()))
		Logger::log(INFO, "Saved render to", filename.c_str());
}

void key_f2(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL && e.key.mod & SDL_KMOD_SHIFT)
		;
	else if (e.key.mod & SDL_KMOD_CTRL)
		;
	else if (e.key.mod & SDL_KMOD_SHIFT)
		;
	else
		appWin.p_rt_renderer->toggleRender(appWin.p_world->threads_N);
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

void key_f4(AppWindow& appWin, SDL_Event& e) {
	if (!(e.key.mod & (SDL_KMOD_CTRL | SDL_KMOD_SHIFT)))
		appWin.p_rt_renderer->toggleSepia();
}

void key_f5(AppWindow& appWin, SDL_Event& e) {
	if (!(e.key.mod & (SDL_KMOD_CTRL | SDL_KMOD_SHIFT)))
		appWin.p_rt_renderer->toggleSupersampling(appWin.p_world->threads_N);
}

void key_f6(AppWindow& appWin, SDL_Event& e) {
	if (!(e.key.mod & (SDL_KMOD_CTRL | SDL_KMOD_SHIFT)))
		appWin.p_rt_renderer->toggleCelShading();
}

void key_f7(AppWindow& appWin, SDL_Event& e) {
	if (!(e.key.mod & (SDL_KMOD_CTRL | SDL_KMOD_SHIFT)))
		appWin.p_rt_renderer->toggleStereoscopy(appWin.p_world->threads_N);
}

void key_f8(AppWindow& appWin, SDL_Event& e) {
	if (!(e.key.mod & (SDL_KMOD_CTRL | SDL_KMOD_SHIFT)))
		appWin.p_rt_renderer->toggleWaveNormals(appWin.p_world->threads_N);
}

void key_f9(AppWindow& appWin, SDL_Event& e) {
	if (!(e.key.mod & (SDL_KMOD_CTRL | SDL_KMOD_SHIFT)))
		appWin.p_rt_renderer->toggleCheckerPattern(appWin.p_world->threads_N);
}

void key_f10(AppWindow& appWin, SDL_Event& e) {
	if (!(e.key.mod & (SDL_KMOD_CTRL | SDL_KMOD_SHIFT)))
		appWin.p_rt_renderer->toggleMarblePattern(appWin.p_world->threads_N);
}

void key_f11(AppWindow& appWin, SDL_Event& e) {
	if (!(e.key.mod & (SDL_KMOD_CTRL | SDL_KMOD_SHIFT)))
		appWin.p_rt_renderer->togglePerlinNoise(appWin.p_world->threads_N);
}

void key_f12(AppWindow& appWin, SDL_Event& e) {
	if (!(e.key.mod & (SDL_KMOD_CTRL | SDL_KMOD_SHIFT)))
		appWin.controlPanelVisible = !appWin.controlPanelVisible;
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

void key_b(AppWindow& appWin, SDL_Event& e) {
	if (e.key.mod & SDL_KMOD_CTRL) 	// backgroud
		appWin.toggleFlag(AW_SHOW_BG);
}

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
	case SDL_SCANCODE_F1:
			key_f1(appWin, e);
		break;
	case SDL_SCANCODE_F2:
			key_f2(appWin, e);
		break;
	case SDL_SCANCODE_F3:
			key_f3(appWin, e);
		break;
	case SDL_SCANCODE_F4:
			key_f4(appWin, e);
		break;
	case SDL_SCANCODE_F5:
			key_f5(appWin, e);
		break;
	case SDL_SCANCODE_F6:
			key_f6(appWin, e);
		break;
	case SDL_SCANCODE_F7:
			key_f7(appWin, e);
		break;
	case SDL_SCANCODE_F8:
			key_f8(appWin, e);
		break;
	case SDL_SCANCODE_F9:
			key_f9(appWin, e);
		break;
	case SDL_SCANCODE_F10:
			key_f10(appWin, e);
		break;
	case SDL_SCANCODE_F11:
			key_f11(appWin, e);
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
