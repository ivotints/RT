#include "rt_renderer.hpp"
#include "app_window.hpp"
#include "camera.hpp"
#include "shape.hpp"
#include "vector_i.hpp"

RT_Renderer::RT_Renderer(SDL_Renderer* renderer_) : renderer(renderer_)
{
	frameTexture = SDL_CreateTexture(
		renderer,
		SDL_PIXELFORMAT_ARGB8888,
		SDL_TEXTUREACCESS_STREAMING,
		AppWindow::width,
		AppWindow::height
	);
	if (!frameTexture)
		Logger::log(ERROR, "RT_Renderer: Unable to create texture", SDL_GetError());
	frame_buffer.create(AppWindow::width, AppWindow::height);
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
		renderer,
		SDL_PIXELFORMAT_ARGB8888,
		SDL_TEXTUREACCESS_STREAMING,
		AppWindow::width,
		AppWindow::height
	);

	if (!frameTexture) {
		Logger::log(ERROR, "RT_Renderer: Unable to create texture", SDL_GetError());
		return false;	
	}
	frame_buffer.create(AppWindow::width, AppWindow::height);
	return true;
}

bool RT_Renderer::beginFrame() {
	frame_buffer.clear();
	return true;
}

bool RT_Renderer::renderMesh(Camera* carema, Shape* shape) {
	return renderMesh(carema, shape, 0, shape->mesh.size());
}

bool RT_Renderer::renderMesh(Camera* camera, Shape* shape, size_t start, size_t count) {
	(void)camera;
	(void)shape;
	size_t i = start;
	for (; i < start + count; ++i) {
		frame_buffer.putPixel(i, i, 1, 0xFFFF0000);
	}
	// glsl::vec4 clip = camera->view_projection_matrix * Vec4(worldPos, 1.0f);

	// if (clip.w <= 0.0f)
	// 	continue; // behind camera (simple reject)
	// frame_buffer.clear(0xFFFFFFFF);
	return true;
}

SDL_Texture* RT_Renderer::endFrame() {
	if (!SDL_LockTexture(frameTexture, nullptr, &pixels, &pitch)) {
		Logger::log(ERROR, "RT_Renderer: Unable to lock texture", SDL_GetError());
		return nullptr;	
	}

	uint8_t* dst = static_cast<uint8_t*>(pixels);
	const uint8_t* src = reinterpret_cast<const uint8_t*>(frame_buffer.pixels);

	const int bytesPerPixel = 4;
	const int srcRowBytes = frame_buffer.width * bytesPerPixel;

	for (int y = 0; y < frame_buffer.height; ++y)
	{
		memcpy(
			dst + y * pitch,
			src + y * frame_buffer.pitch * bytesPerPixel,
			srcRowBytes
		);
	}

	SDL_UnlockTexture(frameTexture);
	SDL_RenderTexture(renderer, frameTexture, NULL, NULL);
	SDL_RenderPresent(renderer);
	return frameTexture;
}
