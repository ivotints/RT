#pragma once

#include "SDL3/SDL.h"
#include "app_window.hpp"
#include "color.hpp"

static const SDL_DialogFileFilter filters_png[] = {
	{ "PNG images", "png" },
	{ "All files", "*" }
};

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

	void *pixels;
	int pitch;

	/* IMPORTANT:
	Do NOT free surface->pixels manually
	Unlock texture after you're done */
	if (SDL_LockTexture(pAppWindow->p_rt_renderer->getMeshTexture(), NULL, &pixels, &pitch))
	{
		SDL_Surface *surface = SDL_CreateSurfaceFrom(
			pAppWindow->p_rt_renderer->getMeshTexture()->w,
			pAppWindow->p_rt_renderer->getMeshTexture()->h,
			PIXEL_FORMAT,
			pixels,
			pitch
		);
		if (!surface) {
			SDL_UnlockTexture(pAppWindow->p_rt_renderer->getMeshTexture());
			Logger::log(ERROR, "Failed to create SDL_Surface", SDL_GetError());
			return;
		}

		if (IMG_SavePNG(surface, *filelist))
			SDL_Log("File: '%s' was written", *filelist);
		else
			SDL_Log("File: '%s' write failure", *filelist);

		SDL_DestroySurface(surface);
		SDL_UnlockTexture(pAppWindow->p_rt_renderer->getMeshTexture());
	}
	SDL_SetRenderTarget(pAppWindow->p_renderer, nullptr);
}
