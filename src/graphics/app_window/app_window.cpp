#include "logger.hpp"
#include "graphics.hpp"
#include "app_window.hpp"
#include "utils.hpp"
#include "draw.hpp"
#include "terminal_line.hpp"

AppWindow::AppWindow(const char* _title, Uint16 _flags, Uint32 _sdl_window_flags)
	: title(_title), flags(_flags), sdl_window_flags(_sdl_window_flags)
{}

AppWindow::~AppWindow()
{}

bool AppWindow::init(World* _p_world) {
	p_world = _p_world;

	Logger::log(DEBUG, "SDL create window and renderer");
	if (!SDL_CreateWindowAndRenderer(title, width, height, sdl_window_flags, &p_window, &p_renderer)) {
		Logger::log(ERROR, "SDL create window", SDL_GetError());
		return false;
	}
	Logger::log(DEBUG, "SDL create window and renderer - OK");
	
	p_rt_renderer = new RT_Renderer(*this, p_renderer);
	if (!p_rt_renderer->isValid()) {
		Logger::log(ERROR, "Failed to create RT_Renderer");
		return false;
	}

	// p_main_menu = new MainMenu(this);
	// p_main_menu->init();
	
	SDL_Surface* p_surface = IMG_Load(BACKGROUND_IMG);
	if (!p_surface) {
		Logger::log(ERROR, "Unable to load backgroud image", SDL_GetError());
	} else{
		Logger::log(DEBUG, "Load backgroud image", BACKGROUND_IMG);
		p_background_texture = SDL_CreateTextureFromSurface(p_renderer, p_surface);
		SDL_DestroySurface(p_surface); // surface больше не нужна
		SDL_SetTextureBlendMode(p_background_texture, SDL_BLENDMODE_NONE);
	}
	// createTextures();
	p_info = new Information;
	if (!p_info || !p_info->init(p_renderer)) {
		Logger::log(ERROR, "Information can't init");
		return false;
	}
	return true;
}

void AppWindow::resize() {
	SDL_GetWindowSize(p_window, &width, &height);
	p_rt_renderer->resize();
}

void AppWindow::setFlag(Uint16 flag) {
	flags |= flag;	// Устанавливаем биты
}

void AppWindow::resetFlag(Uint16 flag) {
	flags &= ~flag;	// Сбрасываем биты
}

bool AppWindow::isFlagSet(Uint16 flag) {
	return (flags & flag) != 0;	// Проверяем биты
}

bool AppWindow::toggleFlag(Uint16 flag) {
	flags ^= flag;	// Переключаем биты
	return (flags & flag) != 0;
}

bool AppWindow::setActiveCamera(int i) {
	if (i > 0 && p_world->active_camera == p_world->cameras.size() - 1)
		p_world->active_camera = 0;
	else if (i < 0 && p_world->active_camera == 0)
		p_world->active_camera = p_world->cameras.size() - 1;
	else
		p_world->active_camera = p_world->active_camera + i;
	printObjectInfo( p_world->cameras[p_world->active_camera]);
	return true;
}

bool AppWindow::setActiveShapeIdx(size_t idx) {
	p_world->active_shape = idx;
	return true;
}

bool AppWindow::setActiveShape(int i) {
	if (i > 0 && p_world->active_shape == p_world->shapes.size() - 1)
		p_world->active_shape = 0;
	else if (i < 0 && p_world->active_shape == 0)
		p_world->active_shape = p_world->shapes.size() - 1;
	else
		p_world->active_shape = p_world->active_shape + i;
	if (p_world->shapes.size() > 1)
		printObjectInfo( p_world->shapes[p_world->active_shape]);
	return true;
}

bool AppWindow::setActivePlane(int i) {
	if (i > 0 && p_world->active_plane == p_world->planes.size() - 1)
		p_world->active_plane = 0;
	else if (i < 0 && p_world->active_plane == 0)
		p_world->active_plane = p_world->planes.size() - 1;
	else
		p_world->active_plane = p_world->active_plane + i;
	if (p_world->planes.size() > 1)
		printObjectInfo( p_world->planes[p_world->active_plane]);
	return true;
}

bool AppWindow::setActiveLight(int i) {
	if (i > 0 && p_world->active_light == p_world->lights.size() - 1)
		p_world->active_light = 0;
	else if (i < 0 && p_world->active_light == 0)
		p_world->active_light = p_world->lights.size() - 1;
	else
		p_world->active_light = p_world->active_light + i;
	if (p_world->lights.size() > 1)
		printObjectInfo( p_world->lights[p_world->active_light]);
	return true;
}

Camera* AppWindow::getActiveCamera() {
	if (p_world->cameras.size() == 0)
		return nullptr;
	return p_world->cameras[p_world->active_camera];
}

Shape* AppWindow::getActiveShape() {
	if (p_world->shapes.size() == 0)
		return nullptr;
	return p_world->shapes[p_world->active_shape];
}

size_t AppWindow::getActiveShapeIdx() {
	return p_world->active_shape;
}

Plane* AppWindow::getActivePlane() {
	if (p_world->planes.size() == 0)
		return nullptr;
	return p_world->planes[p_world->active_plane];
}

Light* AppWindow::getActiveLight() {
	if (p_world->lights.size() == 0)
		return nullptr;
	return p_world->lights[p_world->active_light];
}

void AppWindow::quit() {
	if (p_background_texture) {
		SDL_DestroyTexture(p_background_texture);
		p_background_texture = nullptr;
	}
	// if (p_projection_texture) {
	// 	SDL_DestroyTexture(p_projection_texture);
	// 	p_projection_texture = nullptr;
	// }
	// if (p_projection_surface) {
	// 	SDL_DestroySurface(p_projection_surface);
	// 	p_projection_surface = nullptr;
	// }
	// if (p_main_menu) {
	// 	delete p_main_menu;
	// 	p_main_menu = nullptr;
	// }
	if (p_info) {
		delete p_info;
		p_info = nullptr;
	}
	if (p_renderer)
		SDL_DestroyRenderer(p_renderer);
	if (p_rt_renderer) {
		delete p_rt_renderer;
		p_rt_renderer = nullptr;
	}
	if (p_window)
		SDL_DestroyWindow(p_window);
}

// void AppWindow::drawObjects() {
// 	p_rt_renderer->meshBeginFrame();
// 	if (isFlagSet(DRAW_TLAS))
// 		drawTLAS(this, p_world->bvh.tlas);
// 	traverseTLAS(p_world->bvh.tlas, this);
// 	p_rt_renderer->meshEndFrame();
// }

void AppWindow::drawInfo() {
	if (!isFlagSet(AW_SHOW_INFO))
		return;
	p_info->setText(getActiveShape());
	int w = 0, h = 0;
	TTF_GetTextSize(p_info->getText(), &w, &h);
	TTF_DrawRendererText(p_info->getText(), BORDER_PADDING, height - h - BORDER_PADDING);
}

void AppWindow::rtObjects() {
	// p_rt_renderer->rtBeginFrame();
	p_rt_renderer->renderScene(this->p_world->threads_N);
	// p_rt_renderer->rtEndFrame();
}