#pragma once
#include "graphics.hpp"
#include "main_menu.hpp"
#include "world.hpp"
#include "information.hpp"
#include "rt_renderer.hpp"

#define AW_SHOW_BG 0x0001
#define AW_SHOW_INFO 0x0002
#define AW_SHOW_FSAVE 0x0004
#define AW_SHOW_DIALOG 0x0008
#define DRAW_TLAS 0x0010
#define AW_SHOW_MESH 0x0020
#define AW_SHOW_RT 0x0040

#define BORDER_PADDING 5

#define SHAPE_COLOR 0xFFFFFFFF // 0xAFAFAFFF
#define ACTIVE_SHAPE_COLOR 0xFF0000FF

class AppWindow
{
private:
	const char* title;
	Uint16 flags;
	Uint32 sdl_window_flags;
	// std::size_t active_camera = 0;
	// std::size_t active_shape = 0;
	// std::size_t active_light = 0;
	Information* p_info = nullptr;
public:
	static bool running;
	static int width;
	static int height;
	double dt;
	const double fixedStep = 1.0 / 120.0;

	size_t blas_index = 6;

	SDL_Window* p_window = nullptr;
	SDL_Renderer* p_renderer = nullptr;
	RT_Renderer* p_rt_renderer = nullptr;
	SDL_Texture* p_background_texture = nullptr;
	// SDL_Texture* p_projection_texture = nullptr;
	// SDL_Surface* p_projection_surface = nullptr;
	// MainMenu* p_main_menu = nullptr;
	World* p_world = nullptr;

	AppWindow(const char* = "RT", Uint16 = 0, Uint32 = SDL_WINDOW_RESIZABLE);
	// AppWindow(const char* = "RT", Uint16 = AW_SHOW_INFO, Uint32 = SDL_WINDOW_RESIZABLE);
	// AppWindow(const char* = "RT", Uint16 = AW_SHOW_BG, Uint32 = SDL_WINDOW_RESIZABLE );
	virtual ~AppWindow();

	// void createTextures();

	bool init(World*);
	void resize();
	
	void setFlag(Uint16);
	void resetFlag(Uint16);
	bool isFlagSet(Uint16);
	bool toggleFlag(Uint16);

	bool setActiveCamera(int);
	bool setActiveShape(int);
	bool setActiveShapeIdx(size_t);
	bool setActivePlane(int);
	bool setActiveLight(int);

	Camera* getActiveCamera();
	Shape* getActiveShape();
	size_t getActiveShapeIdx();
	Plane* getActivePlane();
	Light* getActiveLight();

	// void drawObjects();
	void drawInfo();
	void rtObjects();

	void quit();
};
