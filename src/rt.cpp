#include <cstdlib>
#include <iostream>
#include <chrono>
#include <thread>
#include <algorithm>
#include <array>
#include <string>
#include "rt.hpp"
#include "process.hpp"
#include "info.hpp"
#include "graphics.hpp"
#include "app_window.hpp"
#include "key_mouse.hpp"
#include "rt_parser.hpp"
#include "shape_lib.hpp"

namespace {

constexpr float PANEL_X = 12.0f;
constexpr float PANEL_Y = 12.0f;
constexpr float PANEL_WIDTH = 340.0f;
constexpr float PANEL_HEIGHT = 174.0f;
constexpr float BUTTON_X = 20.0f;
constexpr float BUTTON_Y = 70.0f;
constexpr float BUTTON_WIDTH = 98.0f;
constexpr float BUTTON_HEIGHT = 21.0f;
constexpr float BUTTON_X_STEP = 104.0f;
constexpr float BUTTON_Y_STEP = 25.0f;

struct PanelButton
{
	const char* label;
	SDL_Scancode key;
	bool active;
};

std::array<PanelButton, 11> getPanelButtons(AppWindow& appWin)
{
	const RT_Renderer& renderer = *appWin.p_rt_renderer;
	return {{
		{"F1 SAVE", SDL_SCANCODE_F1, false},
		{"F2 RENDER", SDL_SCANCODE_F2, renderer.isRenderEnabled()},
		{"F3 MESH", SDL_SCANCODE_F3, appWin.isFlagSet(AW_SHOW_MESH)},
		{"F4 SEPIA", SDL_SCANCODE_F4, renderer.isSepiaEnabled()},
		{"F5 SUPER", SDL_SCANCODE_F5, renderer.isSupersamplingEnabled()},
		{"F6 CEL", SDL_SCANCODE_F6, renderer.isCelShadingEnabled()},
		{"F7 STEREO", SDL_SCANCODE_F7, renderer.isStereoscopyEnabled()},
		{"F8 WAVES", SDL_SCANCODE_F8, renderer.isWaveNormalsEnabled()},
		{"F9 CHECKER", SDL_SCANCODE_F9, renderer.isCheckerPatternEnabled()},
		{"F10 MARBLE", SDL_SCANCODE_F10, renderer.isMarblePatternEnabled()},
		{"F11 PERLIN", SDL_SCANCODE_F11, renderer.isPerlinNoiseEnabled()}
	}};
}

void drawPanelRect(
	SDL_Renderer* renderer,
	float x,
	float y,
	float width,
	float height,
	Uint8 red,
	Uint8 green,
	Uint8 blue,
	Uint8 alpha = 255)
{
	SDL_SetRenderDrawColor(renderer, red, green, blue, alpha);
	const SDL_FRect rect{x, y, width, height};
	SDL_RenderFillRect(renderer, &rect);
}

void drawControlPanel(AppWindow& appWin)
{
	if (!appWin.controlPanelVisible)
		return;

	SDL_Renderer* renderer = appWin.p_renderer;
	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
	drawPanelRect(
		renderer, PANEL_X, PANEL_Y, PANEL_WIDTH, PANEL_HEIGHT,
		18, 22, 28, 235
	);

	SDL_SetRenderDrawColor(renderer, 235, 240, 245, 255);
	SDL_RenderDebugText(renderer, PANEL_X + 8.0f, PANEL_Y + 8.0f, "RENDER CONTROLS  [F12]");

	const int percent = static_cast<int>(
		appWin.p_rt_renderer->getRenderProgress() * 100.0f
	);
	const std::string status = "PROGRESS " + std::to_string(percent) + "%";
	SDL_RenderDebugText(renderer, PANEL_X + 8.0f, PANEL_Y + 26.0f, status.c_str());
	drawPanelRect(renderer, PANEL_X + 8.0f, PANEL_Y + 42.0f, 324.0f, 8.0f, 45, 50, 56);
	drawPanelRect(
		renderer,
		PANEL_X + 8.0f,
		PANEL_Y + 42.0f,
		324.0f * std::clamp(percent, 0, 100) / 100.0f,
		8.0f,
		55, 180, 90
	);

	const auto buttons = getPanelButtons(appWin);
	for (size_t i = 0; i < buttons.size(); ++i)
	{
		const int column = static_cast<int>(i % 3);
		const int row = static_cast<int>(i / 3);
		const float x = BUTTON_X + column * BUTTON_X_STEP;
		const float y = BUTTON_Y + row * BUTTON_Y_STEP;
		if (i == 0)
			drawPanelRect(renderer, x, y, BUTTON_WIDTH, BUTTON_HEIGHT, 50, 85, 125);
		else if (buttons[i].active)
			drawPanelRect(renderer, x, y, BUTTON_WIDTH, BUTTON_HEIGHT, 45, 135, 70);
		else
			drawPanelRect(renderer, x, y, BUTTON_WIDTH, BUTTON_HEIGHT, 58, 65, 74);

		SDL_SetRenderDrawColor(renderer, 245, 245, 245, 255);
		SDL_RenderDebugText(renderer, x + 7.0f, y + 6.0f, buttons[i].label);
	}

	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
}

bool handleControlPanelClick(AppWindow& appWin, const SDL_MouseButtonEvent& event)
{
	if (!appWin.controlPanelVisible
		|| event.button != SDL_BUTTON_LEFT
		|| event.x < BUTTON_X
		|| event.y < BUTTON_Y)
		return false;

	const int column = static_cast<int>((event.x - BUTTON_X) / BUTTON_X_STEP);
	const int row = static_cast<int>((event.y - BUTTON_Y) / BUTTON_Y_STEP);
	if (column < 0 || column >= 3 || row < 0 || row >= 4)
		return false;

	const float localX = event.x - (BUTTON_X + column * BUTTON_X_STEP);
	const float localY = event.y - (BUTTON_Y + row * BUTTON_Y_STEP);
	if (localX > BUTTON_WIDTH || localY > BUTTON_HEIGHT)
		return false;

	const size_t index = static_cast<size_t>(row * 3 + column);
	const auto buttons = getPanelButtons(appWin);
	if (index >= buttons.size())
		return true;

	SDL_Event keyEvent{};
	keyEvent.type = SDL_EVENT_KEY_UP;
	keyEvent.key.scancode = buttons[index].key;
	keyEvent.key.mod = SDL_KMOD_NONE;
	key_up_handler(appWin, keyEvent);
	return true;
}

}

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
			case SDL_EVENT_KEY_UP:
					key_up_handler(appWin, e);
				break;
			case SDL_EVENT_KEY_DOWN:
					key_down_handler(appWin, e);
				break;
			case SDL_EVENT_MOUSE_WHEEL:
					mouse_wheel(appWin, e);
				break;
			case SDL_EVENT_MOUSE_BUTTON_DOWN:
					handleControlPanelClick(appWin, e.button);
				break;
			default:
				break;
			}
		}

		now = SDL_GetPerformanceCounter();
		appWin.dt = (double)(now - last) / (double)freq; // float в секундах
		last = now;
		// accumulator += appWin.dt;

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
			// }

			// if (appWin.p_projection_texture)
			// 	SDL_RenderTexture(appWin.p_renderer, appWin.p_projection_texture, nullptr, nullptr);

			
			SDL_RenderTexture(appWin.p_renderer, appWin.p_rt_renderer->getFrameTexture(), NULL, NULL);
			drawControlPanel(appWin);
			SDL_RenderPresent(appWin.p_renderer);

			// if (appWin.isFlagSet(AW_SHOW_FSAVE)) {
			// 	appWin.resetFlag(AW_SHOW_FSAVE);
			// 	if (!appWin.isFlagSet(AW_SHOW_DIALOG)) {	
			// 		appWin.setFlag(AW_SHOW_DIALOG);
			// 		const char default_location[] = "~/Pictures";
			// 		SDL_ShowSaveFileDialog(saveCallback, &appWin, appWin.p_window, filters_png, SDL_arraysize(filters_png), default_location);
			// 	}
			// }
			// accumulator -= appWin.fixedStep;
		}
	}

	appWin.quit();
	SDL_Quit();

	Logger::log(DEBUG, "EXIT");
	return EXIT_SUCCESS;
}
