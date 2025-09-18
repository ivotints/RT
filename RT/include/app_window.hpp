#pragma once
#include "graphics.hpp"
#include "main_menu.hpp"
#include "world.hpp"

#define AW_SHOW_BG 0x00000001

#define SHAPE_COLOR 0xFFFFFFFF // 0xAFAFAFFF
#define ACTIVE_SHAPE_COLOR 0xFF7F7FFF

class AppWindow
{
private:
	const char* title;
	Uint16 flags;
	Uint32 sdl_window_flags;
	int width = WIDTH;
	int height = HEIGHT;
	int active_camera = 0;
	int active_shape = 0;
	int active_light = 0;
public:
	static bool running;

	SDL_Window* p_window = nullptr;
	SDL_Renderer* p_renderer = nullptr;
	SDL_Texture* p_background_texture = nullptr;
	SDL_Texture* p_projection_texture = nullptr;
	SDL_Surface* p_projection_surface = nullptr;
	MainMenu* p_main_menu = nullptr;
	World* p_world = nullptr;

	AppWindow(const char* = "RT", Uint16 = 0, Uint32 = SDL_WINDOW_RESIZABLE );
	// AppWindow(const char* = "RT", Uint16 = AW_SHOW_BG, Uint32 = SDL_WINDOW_RESIZABLE );
	~AppWindow();

	void createProjectionTexture();

	bool init(World*);
	
	void setFlag(Uint16);
	void resetFlag(Uint16);
	bool isFlagSet(Uint16);
	bool toggleFlag(Uint16);

	bool setActiveCamera(std::size_t);
	bool setActiveShape(std::size_t);
	bool setActiveLight(std::size_t);

	std::size_t setActiveCamera();
	std::size_t setActiveShape();
	std::size_t setActiveLight();

	void drawObjects();

	void quit();
};
