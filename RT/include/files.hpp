#pragma once

#include "SDL3/SDL.h"
#include "app_window.hpp"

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

	// // Создаём display texture один раз при первом вызове
	// if (!pAppWindow->p_display_texture) {
	//	 pAppWindow->p_display_texture = SDL_CreateTexture(
	//		 pAppWindow->p_renderer,
	//		 SDL_PIXELFORMAT_RGBA8888,
	//		 SDL_TEXTUREACCESS_TARGET,
	//		 pAppWindow->width,
	//		 pAppWindow->height
	//	 );
	//	 if (!pAppWindow->p_display_texture) {
	//		 SDL_Log("CreateTexture failed: %s", SDL_GetError());
	//		 return;
	//	 }
	//	 // Включаем альфа-блендинг для наложения
	//	 SDL_SetTextureBlendMode(pAppWindow->p_display_texture, SDL_BLENDMODE_BLEND);
	// }

	// // Устанавливаем render target
	// SDL_SetRenderTarget(pAppWindow->p_renderer, pAppWindow->p_display_texture);

	// // Очищаем фон
	// SDL_SetRenderDrawColor(pAppWindow->p_renderer, 100, 100, 100, 100);
	// SDL_RenderClear(pAppWindow->p_renderer);

	// // Рисуем слои в порядке отображения
	// if (pAppWindow->p_background_texture && pAppWindow->isFlagSet(AW_SHOW_BG))
	//	 SDL_RenderTexture(pAppWindow->p_renderer, pAppWindow->p_background_texture, nullptr, nullptr);

	// if (pAppWindow->p_projection_texture)
	//	 SDL_RenderTexture(pAppWindow->p_renderer, pAppWindow->p_projection_texture, nullptr, nullptr);

	// // Можно добавлять новые слои здесь:
	// // SDL_RenderTexture(pAppWindow->p_renderer, pAppWindow->p_another_layer, nullptr, nullptr);

	// // Flush для гарантии завершения рендеринга
	// SDL_FlushRenderer(pAppWindow->p_renderer);

	// // Читаем пиксели в surface
	// SDL_Surface* surface = SDL_RenderReadPixels(pAppWindow->p_renderer, nullptr);
	// if (!surface) {
	//	 SDL_Log("RenderReadPixels failed: %s", SDL_GetError());
	//	 SDL_SetRenderTarget(pAppWindow->p_renderer, nullptr);
	//	 return;
	// }

	void *pixels;
	int pitch;

	if (SDL_LockTexture(pAppWindow->p_rt_renderer->getTexture(), NULL, &pixels, &pitch))
	{
		SDL_Surface *surface = SDL_CreateSurfaceFrom(
			pAppWindow->p_rt_renderer->getTexture()->w,
			pAppWindow->p_rt_renderer->getTexture()->h,
			SDL_PIXELFORMAT_RGBA8888,
			pixels,
			pitch
		);
		if (!surface) {
			SDL_UnlockTexture(pAppWindow->p_rt_renderer->getTexture());
			Logger::log(ERROR, "Failed to create SDL_Surface", SDL_GetError());
			return;
		}

		/* IMPORTANT:
		Do NOT free surface->pixels manually
		Unlock texture after you're done */
		
		/* use surface */
		// Сохраняем PNG
		if (IMG_SavePNG(surface, *filelist))
			SDL_Log("File: '%s' was written", *filelist);
		else
			SDL_Log("File: '%s' write failure", *filelist);

		SDL_DestroySurface(surface);
		SDL_UnlockTexture(pAppWindow->p_rt_renderer->getTexture());
	}

	// SDL_DestroySurface(surface);

	// Возвращаем render target к окну
	SDL_SetRenderTarget(pAppWindow->p_renderer, nullptr);
}
