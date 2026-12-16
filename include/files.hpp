#pragma once

#include "SDL3/SDL.h"
#include "app_window.hpp"
#include "color.hpp"

static const SDL_DialogFileFilter filters_png[] = {
	{ "PNG images", "png" },
	{ "All files", "*" }
};

static bool saveFramebufferPNG(AppWindow& appWindow, const char* filename)
{
	FrameBuffer* buffer = appWindow.p_rt_renderer->getFinalFrameBuffer();
	SDL_Surface* surface = SDL_CreateSurfaceFrom(
		buffer->width,
		buffer->height,
		PIXEL_FORMAT,
		buffer->pixels,
		buffer->width * sizeof(Uint32)
	);
	if (!surface) {
		Logger::log(ERROR, "Failed to create SDL_Surface", SDL_GetError());
		return false;
	}

	const bool saved = IMG_SavePNG(surface, filename);
	if (!saved)
		Logger::log(ERROR, "Failed to save PNG", filename, SDL_GetError());
	SDL_DestroySurface(surface);
	return saved;
}

static void SDLCALL saveCallback(void* userdata, const char* const* filelist, int filter)
{
	AppWindow* pAppWindow = (AppWindow*)userdata;

	pAppWindow->resetFlag(AW_SHOW_DIALOG);
	if (!filelist || !*filelist || *filelist[0] == '\000') {
		SDL_Log("Save canceled or invalid file.");
		return;
	}
	(void)filter;

	const char* name = SDL_GetRendererName(pAppWindow->p_renderer);
	SDL_Log("Renderer backend: %s", name ? name : "unknown");

	if (saveFramebufferPNG(*pAppWindow, *filelist))
		SDL_Log("File: '%s' was written", *filelist);
	else
		SDL_Log("File: '%s' write failure", *filelist);
}
