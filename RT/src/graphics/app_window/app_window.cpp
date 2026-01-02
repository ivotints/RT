#include "logger.hpp"
#include "graphics.hpp"
#include "app_window.hpp"
#include "utils.hpp"

AppWindow::AppWindow(const char* _title, Uint16 _flags, Uint32 _sdl_window_flags)
	: title(_title), flags(_flags), sdl_window_flags(_sdl_window_flags)
{}

AppWindow::~AppWindow()
{}

bool AppWindow::init(World* _p_world) {
	this->p_world = _p_world;

	Logger::log(DEBUG, "SDL create window and renderer");
	if (!SDL_CreateWindowAndRenderer(this->title, this->width, this->height, this->sdl_window_flags, &this->p_window, &this->p_renderer)) {
		Logger::log(ERROR, "SDL reate window", SDL_GetError());
		return false;
	}
	Logger::log(DEBUG, "SDL create window and renderer - OK");
	
	p_main_menu = new MainMenu(this);
	this->p_main_menu->init();
	
	SDL_Surface* p_surface = IMG_Load(BACKGROUND_IMG);
	if (!p_surface) {
		Logger::log(ERROR, "Unable to load backgroud image", SDL_GetError());
	} else{
		Logger::log(DEBUG, "Load backgroud image", BACKGROUND_IMG);
		this->p_background_texture = SDL_CreateTextureFromSurface(this->p_renderer, p_surface);
		SDL_DestroySurface(p_surface); // surface больше не нужна
		SDL_SetTextureBlendMode(this->p_background_texture, SDL_BLENDMODE_NONE);
	}
	this->createTextures();
	this->p_info = new Information;
	if (!this->p_info || !this->p_info->init(this->p_renderer)) {
		Logger::log(ERROR, "Information can't init");
		return false;
	}
	return true;
}

void AppWindow::createTextures() {
	Logger::log(DEBUG, "Create textures and surface");
	SDL_GetWindowSize(this->p_window, &this->width, &this->height);

	if (this->p_projection_texture)
		SDL_DestroyTexture(this->p_projection_texture);
	this->p_projection_texture = SDL_CreateTexture(
		this->p_renderer,
		SDL_PIXELFORMAT_RGBA8888,
		SDL_TEXTUREACCESS_STREAMING,
		this->width,
		this->height
	);

	if (this->p_projection_surface)
		SDL_DestroySurface(this->p_projection_surface);
	this->p_projection_surface = SDL_CreateSurface(
		this->p_projection_texture->w,
		this->p_projection_texture->h,
		this->p_projection_texture->format
	);
}

void AppWindow::setFlag(Uint16 flag) {
	this->flags |= flag;	// Устанавливаем биты
}

void AppWindow::resetFlag(Uint16 flag) {
	this->flags &= ~flag;	// Сбрасываем биты
}

bool AppWindow::isFlagSet(Uint16 flag) {
	return (this->flags & flag) != 0;	// Проверяем биты
}

bool AppWindow::toggleFlag(Uint16 flag) {
	this->flags ^= flag;	// Переключаем биты
	return (this->flags & flag) != 0;
}

bool AppWindow::setActiveCamera(int i) {
	if (i > 0 && this->active_camera == this->p_world->cameras.size() - 1)
		this->active_camera = 0;
	else if (i < 0 && this->active_camera == 0)
		this->active_camera = this->p_world->cameras.size() - 1;
	else
		this->active_camera = this->active_camera + i;
	this->p_world->cameras[this->active_camera]->setFlag(CHANGED);
	return true;
}

bool AppWindow::setActiveShape(int i) {
	if (i > 0 && this->active_shape == this->p_world->shapes.size() - 1)
		this->active_shape = 0;
	else if (i < 0 && this->active_shape == 0)
		this->active_shape = this->p_world->shapes.size() - 1;
	else
		this->active_shape = this->active_shape + i;
	this->p_world->shapes[this->active_shape]->setFlag(CHANGED);
	return true;
}

bool AppWindow::setActiveLight(int i) {
	if (i > 0 && this->active_light == this->p_world->lights.size() - 1)
		this->active_light = 0;
	else if (i < 0 && this->active_light == 0)
		this->active_light = this->p_world->lights.size() - 1;
	else
		this->active_light = this->active_light + i;
	this->p_world->lights[this->active_light]->setFlag(CHANGED);
	return true;
}

Camera* AppWindow::getActiveCamera() {
	return this->p_world->cameras[this->active_camera];
}

Shape* AppWindow::getActiveShape() {
	return this->p_world->shapes[this->active_shape];
}

Light* AppWindow::getActiveLight() {
	return this->p_world->lights[this->active_light];
}

void AppWindow::quit() {
	if (this->p_background_texture) {
		SDL_DestroyTexture(this->p_background_texture);
		this->p_background_texture = nullptr;
	}
	if (this->p_projection_texture) {
		SDL_DestroyTexture(this->p_projection_texture);
		this->p_projection_texture = nullptr;
	}
	if (this->p_projection_surface) {
		SDL_DestroySurface(this->p_projection_surface);
		this->p_projection_surface = nullptr;
	}
	if (this->p_main_menu) {
		delete this->p_main_menu;
		this->p_main_menu = nullptr;
	}
	if (this->p_info) {
		delete this->p_info;
		this->p_info = nullptr;
	}
	if (this->p_renderer)
		SDL_DestroyRenderer(this->p_renderer);
	if (this->p_window)
		SDL_DestroyWindow(this->p_window);
}

void AppWindow::drawObjects() {
	if (!this->p_world->cameras.size()
		|| (!this->p_world->shapes.size()
		&& !this->p_world->planes.size())
		|| !this->p_world->lights.size())
		return;

	SDL_memset4(this->p_projection_surface->pixels, 0, this->p_projection_surface->w * this->p_projection_surface->h);	

	if (this->p_world->cameras[this->active_camera]->isFlagSet(CHANGED)) {
		Logger::log(DEBUG, "Camera changed");
		glsl::mat4 M = this->p_world->cameras[this->active_camera]->createViewMatrix();
		this->p_world->cameras[this->active_camera]->setViewMatrix(M);
		M = this->p_world->cameras[this->active_camera]->createPerspectiveMatrix(static_cast<float>(this->width) / this->height);
		this->p_world->cameras[this->active_camera]->setPerspectiveMatrix(M);
	}

	std::vector<Shape*>::iterator it = this->p_world->shapes.begin();
	for (; it != this->p_world->shapes.end(); ++it) {
		if ((*it)->isFlagSet(CHANGED)) {
			Logger::log(DEBUG, "Shape transform");
			(*it)->setTransform();
			(*it)->Transform((*it)->m_transform, (*it)->vertices, (*it)->vertices_w);
			(*it)->updateAABB();
			this->p_world->bvh.build(this->p_world->shapes);
			Logger::log(DEBUG, "Camera transform");
			(*it)->Transform(this->p_world->cameras[this->active_camera]->view_matrix, (*it)->vertices_w, (*it)->vertices_c);
			(*it)->Transform(this->p_world->cameras[this->active_camera]->perspective_matrix, (*it)->vertices_c, (*it)->vertices_pm);
			(*it)->Basis2CameraSpace(this->p_world->cameras[this->active_camera]->view_matrix);
			this->p_world->bvh.transform(
				this->p_world->cameras[this->active_camera]->view_matrix,
				this->p_world->cameras[this->active_camera]->perspective_matrix
			);
			(*it)->resetFlag(CHANGED);
		} else if (this->p_world->cameras[this->active_camera]->isFlagSet(CHANGED)) {
			Logger::log(DEBUG, "Camera transform");
			(*it)->Transform(this->p_world->cameras[this->active_camera]->view_matrix, (*it)->vertices_w, (*it)->vertices_c);
			(*it)->Transform(this->p_world->cameras[this->active_camera]->perspective_matrix, (*it)->vertices_c, (*it)->vertices_pm);
			(*it)->Basis2CameraSpace(this->p_world->cameras[this->active_camera]->view_matrix);
		}

		Uint32 color = SHAPE_COLOR;
		if ((*it)->getPtr() == this->p_world->shapes[this->active_shape]->getPtr())
			color = ACTIVE_SHAPE_COLOR;
		if ((*it)->isFlagSet(DRAW_TRIANGLE))
			(*it)->drawTriangles(this->p_projection_surface, color);
		else if ((*it)->isFlagSet(DRAW_VERTEX))
			(*it)->drawVertices(this->p_projection_surface, color);
	}
	this->p_world->cameras[this->active_camera]->resetFlag(CHANGED);

	SDL_UpdateTexture(this->p_projection_texture, nullptr, this->p_projection_surface->pixels, this->p_projection_surface->pitch);
}

void AppWindow::drawInfo() {
	if (!this->isFlagSet(AW_SHOW_INFO))
		return;
	this->p_info->setText(this->getActiveShape());
	int w = 0, h = 0;
	TTF_GetTextSize(this->p_info->getText(), &w, &h);
	TTF_DrawRendererText(this->p_info->getText(), BORDER_PADDING, this->height - h - BORDER_PADDING);
}
