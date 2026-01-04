#include "rt_renderer.hpp"
#include "app_window.hpp"

RT_Renderer::RT_Renderer(SDL_Renderer* p_renderer_) : p_renderer(p_renderer_)
{
	frameTexture = SDL_CreateTexture(
		p_renderer,
		SDL_PIXELFORMAT_ARGB8888,
		SDL_TEXTUREACCESS_STREAMING,
		AppWindow::width,
		AppWindow::height
	);
	if (!frameTexture)
		Logger::log(ERROR, "RT_Renderer: Unable to create texture", SDL_GetError());
}

RT_Renderer::~RT_Renderer()
{
	if (frameTexture)
		SDL_DestroyTexture(frameTexture);
}

bool RT_Renderer::isValid() {
	return frameTexture ? true : false;
}

bool RT_Renderer::resize() {
	if (frameTexture)
		SDL_DestroyTexture(frameTexture);
	
	frameTexture = SDL_CreateTexture(
		p_renderer,
		SDL_PIXELFORMAT_ARGB8888,
		SDL_TEXTUREACCESS_STREAMING,
		AppWindow::width,
		AppWindow::height
	);

	if (!frameTexture) {
		Logger::log(ERROR, "RT_Renderer: Unable to create texture", SDL_GetError());
		return false;	
	}
	return true;
}

bool RT_Renderer::beginFrame() {
	if (!SDL_LockTexture(frameTexture, nullptr, &pixels, &pitch)) {
		Logger::log(ERROR, "RT_Renderer: Unable to lock texture", SDL_GetError());
		return false;	
	}
	// memcpy(pixels, 0, frameTexture->h * pitch);
	SDL_memset4(pixels, 0, frameTexture->w * frameTexture->h);	
	return true;
}

bool RT_Renderer::renderMesh() {
	return true;
}

SDL_Texture* RT_Renderer::endFrame() {
	SDL_UnlockTexture(frameTexture);
	SDL_RenderTexture(p_renderer, frameTexture, NULL, NULL);
	SDL_RenderPresent(p_renderer);
	return frameTexture;
}
