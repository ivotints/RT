#include <cstdlib>
#include <iostream>
#include <chrono>
#include "rt.hpp"
#include "vector3.hpp"
#include "vector4.hpp"
#include "matrix4.hpp"
#include "process.hpp"
#include "info.hpp"
#include "cuda_simd.hpp"
#include "graphics.hpp"
#include "app_window.hpp"
#include "key_mouse.hpp"
#include "rt_file.hpp"
#include "rt_parser.hpp"

void launch_add_vectors(std::vector<Vector3>&, std::vector<Vector3>&, std::vector<Vector3>&, int);

bool AppWindow::running = true;

int main(int argc, char* argv[])
{
	Scene scene;
	RT_File rt_file(scene);
	RT_Parser rt_parser(rt_file);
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
	
	#ifdef CUDA_AVAILABLE_AT_COMPILE_TIME
		printCUDAInfo();	
	#else
		std::cout << GRN << "[INFO]" << RESET << " 🚧 No CUDA support" << std::endl;
	#endif
	
	printSIMDInfo();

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

	if (!appWin.init()) {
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
		if (appWin.p_background) {
			SDL_RenderTexture(appWin.p_renderer, appWin.p_background, nullptr, nullptr);
		}
		appWin.p_main_menu->draw();

		SDL_RenderPresent(appWin.p_renderer);
	}

	appWin.quit();
	TTF_Quit();
	SDL_Quit();

	deleteVElements(scene.cameras);
	deleteVElements(scene.lights);
	deleteVElements(scene.shapes);
	deleteMElements(scene.materials);

	Logger::log(DEBUG, "EXIT");
	return EXIT_SUCCESS;
}
