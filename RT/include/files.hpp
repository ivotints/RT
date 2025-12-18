#pragma once

#include "SDL3/SDL.h"
#include "app_window.hpp"

static const SDL_DialogFileFilter filters_png[] = {
	{ "PNG images",  "png" },
	{ "All files",   "*" }
};

static void SDLCALL saveCallback(void* userdata, const char* const* filelist, int filter)
{
	AppWindow* pAppWindow = (AppWindow*)userdata;
	pAppWindow->resetFlag(AW_SHOW_DIALOG);
	if (!filelist) {
		SDL_Log("An error occured: %s", SDL_GetError());
		return;
	} else if (!*filelist) {
		SDL_Log("The user did not select any file.");
		SDL_Log("Most likely, the dialog was canceled.");
		return;
	}
	(void)filter;

	SDL_Surface* surface = SDL_RenderReadPixels(pAppWindow->p_renderer, nullptr);
	if (!surface) {
		SDL_Log("RenderReadPixels failed: %s", SDL_GetError());
		return;
	}

	if (!surface) {
		SDL_Log("CreateSurface failed: %s", SDL_GetError());
		return;
	}

	if (IMG_SavePNG(surface, *filelist))
		SDL_Log("File: '%s' was written", *filelist);
	else
		SDL_Log("File: '%s' write failure", *filelist);
	
	SDL_DestroySurface(surface);
};
