#include <cstdlib>
#include <iostream>
#include <chrono>
#include <vector>
#include "rt.hpp"
#include "object.hpp"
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
	RT_File rt_file;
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
	if ( !SDL_Init( SDL_INIT_VIDEO | SDL_INIT_EVENTS ) ) {
		Logger::log(ERROR, "SDL could not initialize", SDL_GetError());
		return EXIT_FAILURE;
	} else
		Logger::log(INFO, "SDL initialize - OK");

	AppWindow appWin;

	if ( !appWin.init()) {
		Logger::log(ERROR, "AppWindow could not initialize");
		return EXIT_FAILURE;
	} else
		Logger::log(INFO, "AppWindow initialize - OK");
	
	// Initialize SDL_ttf
	if ( !TTF_Init() ) {
		Logger::log(ERROR, "SDL_ttf could not initialize", SDL_GetError());
		return EXIT_FAILURE;
	} else
		Logger::log(INFO, "SDL_ttf initialize - OK");

	SDL_Surface* p_surface = IMG_Load(BACKGROUND_IMG);
	if (!p_surface) {
		Logger::log(ERROR, "Unable to load backgroud image", SDL_GetError());
	} else{
		Logger::log(DEBUG, "Load backgroud image", BACKGROUND_IMG);
		appWin.p_background = SDL_CreateTextureFromSurface(appWin.p_renderer, p_surface);
		SDL_DestroySurface(p_surface); // surface больше не нужна
		p_surface = nullptr;
		SDL_SetTextureBlendMode(appWin.p_background, SDL_BLENDMODE_NONE);
	}

	appWin.main_menu.init(&appWin);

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
			// int w, h;
			// SDL_GetRendererOutputSize(appWin.p_renderer, &w, &h);
			// SDL_Rect dstRect = { 0, 0, w, h };
			// SDL_RenderCopyEx(appWin.p_renderer, appWin.p_background, nullptr, &dstRect,
			// 					0.0,          // угол в градусах
    		// 					nullptrptr,        // центр вращения (nullptrptr = центр dstRect)
    		// 					SDL_FLIP_HORIZONTAL);
			SDL_RenderTexture(appWin.p_renderer, appWin.p_background, nullptr, nullptr);
			}
		appWin.main_menu.draw();

		SDL_RenderPresent(appWin.p_renderer);
	}

	SDL_DestroyWindow(appWin.p_window);

	// Quit SDL
	TTF_Quit();
	SDL_Quit();

	Logger::log(DEBUG, "EXIT");
	return EXIT_SUCCESS;
}
