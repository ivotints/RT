#include <cstdlib>
#include <iostream>
#include <chrono>
#include "rt.hpp"
#include "process.hpp"
#include "info.hpp"
#include "cuda_simd.hpp"
#include "graphics.hpp"
#include "app_window.hpp"
#include "key_mouse.hpp"
#include "rt_parser.hpp"

bool AppWindow::running = true;

int main(int argc, char* argv[])
{
	#ifdef CUDACC
		printCUDAInfo();
	#else
		Logger::log(INFO, "🚧 No CUDA support");
	#endif

	printSIMDInfo();

	World world;
	RT_Parser rt_parser(world);
	switch (argc)
	{
	case 1:
		break;
	case 2:
		if (!rt_parser.open(argv[1]) || !rt_parser.read())
			return EXIT_FAILURE;
		break;
	default:
		Logger::log(ERROR, "Wrong number of arguments");
		return EXIT_FAILURE;
		break;
	}

	// Initialize SDL
	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) {
		Logger::log(ERROR, "SDL could not initialize", SDL_GetError());
		return EXIT_FAILURE;
	} else
		Logger::log(INFO, "SDL initialize - OK");

	// Initialize SDL_ttf
	if (!TTF_Init()) {
		Logger::log(ERROR, "SDL_ttf could not initialize", SDL_GetError());
		return EXIT_FAILURE;
	} else
		Logger::log(INFO, "SDL_ttf initialize - OK");

	AppWindow appWin;

	if (!appWin.init(&world)) {
		Logger::log(ERROR, "AppWindow could not initialize");
		return EXIT_FAILURE;
	} else
		Logger::log(INFO, "AppWindow initialize - OK");

	SDL_Event e;

	RGBA8 _color;
	_color.rgba = BACKGROUND_COLOR;
	while (AppWindow::running) {
		while (SDL_PollEvent(&e)) {
			switch (e.type)
			{
			case SDL_EVENT_QUIT:
					AppWindow::running = false;
				break;
			case SDL_EVENT_WINDOW_RESIZED:
					appWin.createProjectionTexture();
				break;
			case SDL_EVENT_KEY_UP:
					key_handler(appWin, e);
				break;
			case SDL_EVENT_MOUSE_BUTTON_UP:
					mouse_handler(appWin, e);
				break;
			default:
				break;
			}
		}

		SDL_SetRenderDrawBlendMode(appWin.p_renderer, SDL_BLENDMODE_NONE);
		SDL_SetRenderDrawColor(appWin.p_renderer, _color.r, _color.g, _color.b, _color.a);
        SDL_RenderClear(appWin.p_renderer);
		if (appWin.p_background_texture && appWin.isFlagSet(AW_SHOW_BG)) {
			SDL_RenderTexture(appWin.p_renderer, appWin.p_background_texture, nullptr, nullptr);
		}
		appWin.p_main_menu->draw();

		SDL_RenderPresent(appWin.p_renderer);
	}

	appWin.quit();
	TTF_Quit();
	SDL_Quit();

	deleteVElements(world.cameras);
	deleteVElements(world.lights);
	deleteVElements(world.shapes);
	deleteMElements(world.materials);

	Logger::log(DEBUG, "EXIT");
	return EXIT_SUCCESS;
}
