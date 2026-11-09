#include <cstdlib>
#include <iostream>
#include <chrono>
#include <thread>
#include "rt.hpp"
#include "process.hpp"
#include "info.hpp"
#include "cuda_simd.hpp"
#include "graphics.hpp"
#include "app_window.hpp"
#include "key_mouse.hpp"
#include "rt_parser.hpp"
#include "files.hpp"
#include "shape_lib.hpp"

bool AppWindow::running = true;
int AppWindow::width = WIDTH;
int AppWindow::height = HEIGHT;

int main(int argc, char* argv[])
{
	printSIMDInfo();

	World world;
	Shape_Lib shape_lib;
	size_t shape_count;
	std::vector<std::thread> threads;
	unsigned n = std::thread::hardware_concurrency();
	switch (argc)
	{
	case 2:
		Logger::log(INFO, "Create WORLD - begin");
		if (!parseRT(argv[1], world))
			return EXIT_FAILURE;
		Logger::log(INFO, "Create WORLD - parser finish, size", world.shapes.size());
		if (world.cameras.size() == 0) {
			Logger::log(WARNING, "No camera detected.");
			return EXIT_FAILURE;
		}

		if (world.shapes.size() == 0 && world.planes.size() == 0) {
			Logger::log(WARNING, "No object detected.");
			return EXIT_FAILURE;
		}

		if (world.lights.size() == 0 && (world.ambientStrength <= 0.f) ) {
			Logger::log(WARNING, "It's too dark! Turn on the light, please.");
			return EXIT_FAILURE;
		}

		shape_count = world.shapes.size();
		for (size_t idx = 0; idx < shape_count; ++idx)
		{
			ObjectType type = world.shapes[idx]->type;
			// world.shapes[idx]->build(shape_lib.lib[type]);
			threads.emplace_back(
				[&, idx, type](){
					world.shapes[idx]->build(shape_lib.lib[type]);
				}
			);

			// Если потоков слишком много — join и очистка
			if (threads.size() == n)
			{
				for (auto& t : threads) t.join();
				threads.clear();
			}
		}
		for (auto& t : threads) t.join();

		Logger::log(INFO, "Create WORLD - end");
		break;
	default:
		Logger::log(ERROR, "Wrong number of arguments");
		return EXIT_FAILURE;
		break;
	}
	
	// Shape_Lib::save(*world.shapes[0]);
	// Shape_Lib::save(*world.shapes[1]);
	// Shape_Lib::save(*world.shapes[2]);
	// Shape_Lib::save(*world.shapes[3]);
	// Shape_Lib::save(*world.shapes[4]);
	// Shape_Lib::save(*world.shapes[5]);
	// Shape_Lib::save(*world.shapes[6]);
	// Shape_Lib::save(*world.shapes[7]);
	// Shape_Lib::save(*world.shapes[8]);
	// Shape_Lib::save(*world.shapes[9]);

	// world.shapes[1]->vertices.clear();
	// world.shapes[1]->vertices = world.shapes[1]->loadVector<glsl::vec4>("vertices.bin");
	// world.shapes[1]->vertices_w.clear();
	// world.shapes[1]->vertices_w = world.shapes[1]->loadVector<glsl::vec4>("vertices_w.bin");
	// world.shapes[1]->normals.clear();
	// world.shapes[1]->normals = world.shapes[1]->loadVector<glsl::vec4>("normals.bin");
	// world.shapes[1]->mesh.clear();
	// world.shapes[1]->mesh = world.shapes[1]->loadVector<VectorI3>("mesh.bin");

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
	// appWin.getActiveCamera()->setProjectionMatrix(static_cast<float>(appWin.width) / appWin.height);

	for (auto& item : appWin.p_world->cameras) {
        item->setAspect(static_cast<float>(appWin.width) / appWin.height);
    }
	// appWin.getActiveCamera()->setAspect(static_cast<float>(appWin.width) / appWin.height);
	appWin.setFlag(AW_SHOW_MESH);

	SDL_Event e;

	Color bg_color;
	bg_color.setPixelFormat(BACKGROUND_COLOR);

	SDL_SetRenderDrawBlendMode(appWin.p_renderer, SDL_BLENDMODE_NONE);
	SDL_SetRenderDrawColor(appWin.p_renderer, bg_color.rgba.r, bg_color.rgba.g, bg_color.rgba.b, bg_color.rgba.a);

	const uint64_t freq = SDL_GetPerformanceFrequency();
	uint64_t now, last = SDL_GetPerformanceCounter();
	// double accumulator = 0.0;

	while (AppWindow::running) {
		while (SDL_PollEvent(&e)) {
			switch (e.type)
			{
			case SDL_EVENT_QUIT:
					AppWindow::running = false;
				break;
			case SDL_EVENT_WINDOW_RESIZED:
					// appWin.createTextures();
					appWin.resize();
					// appWin.getActiveCamera()->setProjectionMatrix(static_cast<float>(appWin.width) / appWin.height);
					for (auto& item : appWin.p_world->cameras) {
						item->setAspect(static_cast<float>(appWin.width) / appWin.height);
					}
					// appWin.getActiveCamera()->setAspect(static_cast<float>(appWin.width) / appWin.height);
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

		now = SDL_GetPerformanceCounter();
		appWin.dt = (double)(now - last) / (double)freq; // float в секундах
		last = now;
		// accumulator += appWin.dt;

		appWin.p_world->bvh.build(appWin.p_world->shapes, appWin.p_world->shapesIndices);
		// while (accumulator >= appWin.fixedStep)
		{
			SDL_RenderClear(appWin.p_renderer);
			// renderFinal
			// if (appWin.p_background_texture && appWin.isFlagSet(AW_SHOW_BG))
			// 	SDL_RenderTexture(appWin.p_renderer, appWin.p_background_texture, nullptr, nullptr);
			if (!appWin.isFlagSet(AW_SHOW_DIALOG))
				appWin.p_rt_renderer->renderFinal();

			// if (appWin.isFlagSet(AW_SHOW_RT)) {
			// 	appWin.p_rt_renderer->rtEndFrame();
			// }

			// if (appWin.isFlagSet(AW_SHOW_MESH)) {
			// 	appWin.drawObjects();
			// 	appWin.drawInfo();
			// }

			// if (appWin.p_projection_texture)
			// 	SDL_RenderTexture(appWin.p_renderer, appWin.p_projection_texture, nullptr, nullptr);

			
			SDL_RenderTexture(appWin.p_renderer, appWin.p_rt_renderer->getFrameTexture(), NULL, NULL);
			// appWin.p_main_menu->draw();
			SDL_RenderPresent(appWin.p_renderer);

			if (appWin.isFlagSet(AW_SHOW_FSAVE)) {
				appWin.resetFlag(AW_SHOW_FSAVE);
				if (!appWin.isFlagSet(AW_SHOW_DIALOG)) {	
					appWin.setFlag(AW_SHOW_DIALOG);
					const char default_location[] = "~/Pictures";
					SDL_ShowSaveFileDialog(saveCallback, &appWin, appWin.p_window, filters_png, SDL_arraysize(filters_png), default_location);
				}
			}
			// accumulator -= appWin.fixedStep;
		}
	}

	appWin.quit();
	TTF_Quit();
	SDL_Quit();

	Logger::log(DEBUG, "EXIT");
	return EXIT_SUCCESS;
}
