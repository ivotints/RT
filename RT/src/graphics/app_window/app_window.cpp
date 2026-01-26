#include "logger.hpp"
#include "graphics.hpp"
#include "app_window.hpp"
#include "utils.hpp"
#include "draw.hpp"

AppWindow::AppWindow(const char* _title, Uint16 _flags, Uint32 _sdl_window_flags)
	: title(_title), flags(_flags), sdl_window_flags(_sdl_window_flags)
{}

AppWindow::~AppWindow()
{

}

bool AppWindow::init(World* _p_world) {
	p_world = _p_world;

	Logger::log(DEBUG, "SDL create window and renderer");
	if (!SDL_CreateWindowAndRenderer(title, width, height, sdl_window_flags, &p_window, &p_renderer)) {
		Logger::log(ERROR, "SDL create window", SDL_GetError());
		return false;
	}
	Logger::log(DEBUG, "SDL create window and renderer - OK");
	
	p_rt_renderer = new RT_Renderer(p_renderer);
	if (!p_rt_renderer->isValid()) {
		Logger::log(ERROR, "Failed to create RT_Renderer");
		return false;
	}

	p_main_menu = new MainMenu(this);
	p_main_menu->init();
	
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

// void AppWindow::createTextures() {
// 	Logger::log(DEBUG, "Create textures and surface");
// 	SDL_GetWindowSize(p_window, &width, &height);

// 	if (p_projection_texture)
// 		SDL_DestroyTexture(p_projection_texture);
// 	p_projection_texture = SDL_CreateTexture(
// 		p_renderer,
// 		SDL_PIXELFORMAT_RGBA8888,
// 		SDL_TEXTUREACCESS_STREAMING,
// 		width,
// 		height
// 	);

// 	// if (p_projection_surface)
// 	// 	SDL_DestroySurface(p_projection_surface);
// 	// p_projection_surface = SDL_CreateSurface(
// 	// 	p_projection_texture->w,
// 	// 	p_projection_texture->h,
// 	// 	p_projection_texture->format
// 	// );
// }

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
	if (i > 0 && active_camera == p_world->cameras.size() - 1)
		active_camera = 0;
	else if (i < 0 && active_camera == 0)
		active_camera = p_world->cameras.size() - 1;
	else
		active_camera = active_camera + i;
	return true;
}

bool AppWindow::setActiveShape(int i) {
	if (i > 0 && active_shape == p_world->shapes.size() - 1)
		active_shape = 0;
	else if (i < 0 && active_shape == 0)
		active_shape = p_world->shapes.size() - 1;
	else
		active_shape = active_shape + i;
	return true;
}

bool AppWindow::setActiveLight(int i) {
	if (i > 0 && active_light == p_world->lights.size() - 1)
		active_light = 0;
	else if (i < 0 && active_light == 0)
		active_light = p_world->lights.size() - 1;
	else
		active_light = active_light + i;
	return true;
}

Camera* AppWindow::getActiveCamera() {
	return p_world->cameras[active_camera];
}

Shape* AppWindow::getActiveShape() {
	return p_world->shapes[active_shape];
}

Light* AppWindow::getActiveLight() {
	return p_world->lights[active_light];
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
	if (p_main_menu) {
		delete p_main_menu;
		p_main_menu = nullptr;
	}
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

void AppWindow::drawObjects() {
	// if (!p_world->cameras.size()
	// 	|| (!p_world->shapes.size()
	// 	&& !p_world->planes.size())
	// 	|| !p_world->lights.size())
	// 	return;

	// SDL_memset4(p_projection_surface->pixels, 0, p_projection_surface->w * p_projection_surface->h);	

	p_rt_renderer->beginFrame();
	traverseTLAS(p_world->bvh.tlas, this);
	drawBVH(this, p_world->bvh.tlas);
	p_rt_renderer->endFrame();

	// std::vector<Shape*>::iterator it = p_world->shapes.begin();
	// for (; it != p_world->shapes.end(); ++it) {

	// }

	// SDL_UpdateTexture(p_projection_texture, nullptr, p_projection_surface->pixels, p_projection_surface->pitch);
}

void AppWindow::drawInfo() {
	if (!isFlagSet(AW_SHOW_INFO))
		return;
	p_info->setText(getActiveShape());
	int w = 0, h = 0;
	TTF_GetTextSize(p_info->getText(), &w, &h);
	TTF_DrawRendererText(p_info->getText(), BORDER_PADDING, height - h - BORDER_PADDING);
}
