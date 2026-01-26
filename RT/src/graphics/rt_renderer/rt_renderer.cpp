#include <algorithm>
#include "rt_renderer.hpp"
#include "app_window.hpp"
#include "camera.hpp"
#include "shape.hpp"
#include "vector_i.hpp"
#include "draw.hpp"

RT_Renderer::RT_Renderer(SDL_Renderer* renderer_) : renderer(renderer_)
{
	frameTexture = SDL_CreateTexture(
		renderer,
		SDL_PIXELFORMAT_RGBA8888,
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

SDL_Texture* RT_Renderer::getTexture() {
	return frameTexture;
}

FrameBuffer* RT_Renderer::getFrameBuffer() {
	return &frame_buffer;
}

bool RT_Renderer::isValid() {
	return frameTexture ? true : false;
}

bool RT_Renderer::resize() {
	if (frameTexture)
		SDL_DestroyTexture(frameTexture);
	
	frameTexture = SDL_CreateTexture(
		renderer,
		SDL_PIXELFORMAT_RGBA8888,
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

bool RT_Renderer::renderMesh(AppWindow* appWin, Shape* shape) {
	return renderMesh(appWin, shape, 0, shape->mesh.size());
}

bool RT_Renderer::renderMesh(AppWindow* appWin, Shape* shape, size_t start, size_t count) {
	drawBVH(appWin, shape->blas);
	VectorI3 triangle;
	glsl::vec4 v1, v2, v3;
	glsl::vec3 ndc1, ndc2, ndc3;
	PointZ pz1, pz2, pz3;
	VectorI2 vi1, vi2, vi3;
	uint32_t idx;
	Uint32 color = SHAPE_COLOR;
	Camera* camera = appWin->getActiveCamera();

	if (shape == appWin->getActiveShape())
		color = ACTIVE_SHAPE_COLOR;
	
	bool draw_tris = shape->isFlagSet(DRAW_TRIANGLE);

	size_t i = start;
	for (; i < start + count; ++i) {
		idx = shape->triIndices[i];
		triangle.x = shape->mesh[idx].x;
		triangle.y = shape->mesh[idx].y;
		triangle.z = shape->mesh[idx].z;
		// v1 = camera->view_projection_matrix * shape->vertices_w[triangle.x];
		// v2 = camera->view_projection_matrix * shape->vertices_w[triangle.y];
		// v3 = camera->view_projection_matrix * shape->vertices_w[triangle.z];

		// ndc1 = glsl::vec3(v1.x / v1.w, v1.y / v1.w, v1.z / v1.w);
		// ndc2 = glsl::vec3(v2.x / v2.w, v2.y / v2.w, v2.z / v2.w);
		// ndc3 = glsl::vec3(v3.x / v3.w, v3.y / v3.w, v3.z / v3.w);

		// vi1 = VectorI2(
		// 		static_cast<int>(round((ndc1.x * 0.5f + 0.5f) * AppWindow::width)),
		// 		static_cast<int>(round((1.0f - (ndc1.y * 0.5f + 0.5f)) * AppWindow::height))
		// 		// static_cast<int>(round((ndc1.x + 1) * 0.5f * AppWindow::width)),
		// 		// static_cast<int>(round((1 - ndc1.y) * 0.5f * AppWindow::height))
		// 	);

		// vi2 = VectorI2(
		// 		static_cast<int>(round((ndc2.x * 0.5f + 0.5f) * AppWindow::width)),
		// 		static_cast<int>(round((1.0f - (ndc2.y * 0.5f + 0.5f)) * AppWindow::height))
		// 		// static_cast<int>(round((ndc2.x + 1) * 0.5f * AppWindow::width)),
		// 		// static_cast<int>(round((1 - ndc2.y) * 0.5f * AppWindow::height))
		// 	);

		// vi3 = VectorI2(
		// 		static_cast<int>(round((ndc3.x * 0.5f + 0.5f) * AppWindow::width)),
		// 		static_cast<int>(round((1.0f - (ndc3.y * 0.5f + 0.5f)) * AppWindow::height))
		// 		// static_cast<int>(round((ndc3.x + 1) * 0.5f * AppWindow::width)),
		// 		// static_cast<int>(round((1 - ndc3.y) * 0.5f * AppWindow::height))
		// 	);

		pz1 = getPointZ(camera->view_projection_matrix, shape->vertices_w[triangle.x]);
		pz2 = getPointZ(camera->view_projection_matrix, shape->vertices_w[triangle.y]);
		pz3 = getPointZ(camera->view_projection_matrix, shape->vertices_w[triangle.z]);

		if (draw_tris) {
			// PointZ pz1 {vi1, ndc1.z};
			// PointZ pz2 {vi2, ndc2.z};
			// PointZ pz3 {vi3, ndc3.z};
			drawLine(&frame_buffer, pz1, pz2, color);
			drawLine(&frame_buffer, pz2, pz3, color);
			drawLine(&frame_buffer, pz3, pz1, color);
		} else {
			frame_buffer.putPixel(pz1.p.x, pz1.p.y, pz1.ndc_z, color);
			frame_buffer.putPixel(pz2.p.x, pz2.p.y, pz2.ndc_z, color);
			frame_buffer.putPixel(pz3.p.x, pz3.p.y, pz3.ndc_z, color);
		}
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
