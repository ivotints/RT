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
#include "files.hpp"

bool AppWindow::running = true;
int AppWindow::width = WIDTH;
int AppWindow::height = HEIGHT;

int main(int argc, char* argv[])
{
	#ifdef CUDACC
		printCUDAInfo();
	#else
		Logger::log(INFO, "🚧\tNo CUDA support");
	#endif

	printSIMDInfo();

	World world;
	RT_Parser rt_parser(world);
	std::vector<Shape*>::iterator it;
	switch (argc)
	{
	case 1:
		break;
	case 2:
		if (!rt_parser.open(argv[1]) || !rt_parser.read())
			return EXIT_FAILURE;
		if (world.cameras.size() == 0) {
			Logger::log(WARNING, "No camera detected");
			return EXIT_FAILURE;
		}

		if (world.shapes.size() == 0 && world.planes.size() == 0) {
			Logger::log(WARNING, "No object detected");
			return EXIT_FAILURE;
		}

		if (world.lights.size() == 0) {
			Logger::log(WARNING, "It's too dark! Turn on the light, please");
			return EXIT_FAILURE;
		}

		it = world.shapes.begin();
		for (; it != world.shapes.end(); ++it)
			(*it)->build();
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

	SDL_SetHint("SDL_FILE_DIALOG_BACKEND", "zenity");

	Logger::log(INFO, "SDL MAJOR VERSION", SDL_MAJOR_VERSION);
	Logger::log(INFO, "SDL MINOR VERSION", SDL_MINOR_VERSION);
	Logger::log(INFO, "SDL MICRO VERSION", SDL_MICRO_VERSION);

	AppWindow appWin;

	if (!appWin.init(&world)) {
		Logger::log(ERROR, "AppWindow could not initialize");
		return EXIT_FAILURE;
	} else
		Logger::log(INFO, "AppWindow initialize - OK");

	// ШЛЯПА
	appWin.getActiveCamera()->setViewMatrix();
	appWin.getActiveCamera()->setProjectionMatrix(static_cast<float>(appWin.width) / appWin.height);

	SDL_Event e;

	RGBA8 bg_color;
	bg_color.rgba = BACKGROUND_COLOR;

	Uint64 NOW = SDL_GetPerformanceCounter();
	Uint64 LAST = 0;

	SDL_SetRenderDrawBlendMode(appWin.p_renderer, SDL_BLENDMODE_NONE);
	SDL_SetRenderDrawColor(appWin.p_renderer, bg_color.r, bg_color.g, bg_color.b, bg_color.a);

	while (AppWindow::running) {
		LAST = NOW;
		NOW = SDL_GetPerformanceCounter();
		appWin.dt = (float)(NOW - LAST) / (float)SDL_GetPerformanceFrequency(); // float в секундах

		while (SDL_PollEvent(&e)) {
			switch (e.type)
			{
			case SDL_EVENT_QUIT:
					AppWindow::running = false;
				break;
			case SDL_EVENT_WINDOW_RESIZED:
					appWin.createTextures();
					appWin.getActiveCamera()->setProjectionMatrix(static_cast<float>(appWin.width) / appWin.height);
				break;
			case SDL_EVENT_KEY_UP:
					key_up_handler(appWin, e);
				break;
			case SDL_EVENT_KEY_DOWN:
					key_down_handler(appWin, e);
				break;
			case SDL_EVENT_MOUSE_BUTTON_UP:
					mouse_up_handler(appWin, e);
				break;
			case SDL_EVENT_MOUSE_WHEEL:
					mouse_wheel(appWin, e);
				break;
			default:
				break;
			}
		}
		
        SDL_RenderClear(appWin.p_renderer);
		if (appWin.p_background_texture && appWin.isFlagSet(AW_SHOW_BG))
			SDL_RenderTexture(appWin.p_renderer, appWin.p_background_texture, nullptr, nullptr);
		
		world.bvh.build(world.shapes);
		appWin.drawObjects();
		appWin.drawInfo();

		// if (appWin.p_projection_texture)
		// 	SDL_RenderTexture(appWin.p_renderer, appWin.p_projection_texture, nullptr, nullptr);
		appWin.p_main_menu->draw();
		SDL_RenderPresent(appWin.p_renderer);

		if (appWin.isFlagSet(AW_SHOW_FSAVE)) {
			appWin.resetFlag(AW_SHOW_FSAVE);
			if (!appWin.isFlagSet(AW_SHOW_DIALOG)) {	
				appWin.setFlag(AW_SHOW_DIALOG);
				const char default_location[] = "~/Pictures";
				SDL_ShowSaveFileDialog(saveCallback, &appWin, appWin.p_window, filters_png, SDL_arraysize(filters_png), default_location);
			}
		}
	}

	appWin.quit();
	TTF_Quit();
	SDL_Quit();

	Logger::log(DEBUG, "EXIT");
	return EXIT_SUCCESS;
}
