#include <algorithm>
#include "rt_renderer.hpp"
#include "app_window.hpp"
#include "camera.hpp"
#include "shape.hpp"
#include "vector_i.hpp"
#include "draw.hpp"
#include "color.hpp"

RT_Renderer::RT_Renderer(AppWindow& appWin_,SDL_Renderer* renderer_) : appWin(appWin_), renderer(renderer_)
{
	resize();
}

RT_Renderer::~RT_Renderer()
{
	if (meshFrameTexture)
		SDL_DestroyTexture(meshFrameTexture);
	if (rtFrameTexture)
		SDL_DestroyTexture(meshFrameTexture);
}

SDL_Texture* RT_Renderer::getMeshTexture() {
	return meshFrameTexture;
}

FrameBuffer* RT_Renderer::getMeshFrameBuffer() {
	return &meshFrameBuffer;
}

bool RT_Renderer::isValid() {
	return meshFrameTexture ? rtFrameTexture ? true : false : false;
}

bool RT_Renderer::resize() {
	if (meshFrameTexture)
		SDL_DestroyTexture(meshFrameTexture);
	
	meshFrameTexture = SDL_CreateTexture(
		renderer,
		PIXEL_FORMAT,
		SDL_TEXTUREACCESS_STREAMING,
		AppWindow::width,
		AppWindow::height
	);
	if (!meshFrameTexture)
		Logger::log(ERROR, "RT_Renderer: Unable to create texture", SDL_GetError());
	meshFrameBuffer.create(AppWindow::width, AppWindow::height);
	
	if (rtFrameTexture)
		SDL_DestroyTexture(rtFrameTexture);
	rtFrameTexture = SDL_CreateTexture(
		renderer,
		PIXEL_FORMAT,
		SDL_TEXTUREACCESS_STREAMING,
		AppWindow::width,
		AppWindow::height
	);
	if (!rtFrameTexture)
		Logger::log(ERROR, "RT_Renderer: Unable to create texture", SDL_GetError());
	rtFrameBuffer.create(AppWindow::width, AppWindow::height);
	return true;
}

bool RT_Renderer::meshBeginFrame() {
	meshFrameBuffer.clear();
	return true;
}

bool RT_Renderer::renderMesh(Shape* shape) {
	// return renderMesh(appWin, shape, 0, shape->mesh.size());
	drawShapeBLAS_Leaf(&appWin, shape, shape->blas);
	return true;
}

bool RT_Renderer::renderMesh(Shape* shape, size_t start, size_t count) {
	VectorI3 triangle;
	glsl::vec4 v1, v2, v3;
	glsl::vec3 ndc1, ndc2, ndc3;
	PointZ pz1, pz2, pz3;
	VectorI2 vi1, vi2, vi3;
	uint32_t idx;
	Uint32 color = SHAPE_COLOR;
	Camera* camera = appWin.getActiveCamera();

	if (shape == appWin.getActiveShape())
		color = ACTIVE_SHAPE_COLOR;
	
	bool draw_tris = shape->isFlagSet(DRAW_TRIANGLE);

	size_t i = start;
	for (; i < start + count; ++i) {
		idx = shape->triIndices[i];
		triangle.x = shape->mesh[idx].x;
		triangle.y = shape->mesh[idx].y;
		triangle.z = shape->mesh[idx].z;

		pz1 = getPointZ(camera->view_projection_matrix, shape->vertices_w[triangle.x]);
		pz2 = getPointZ(camera->view_projection_matrix, shape->vertices_w[triangle.y]);
		pz3 = getPointZ(camera->view_projection_matrix, shape->vertices_w[triangle.z]);

		if (draw_tris) {
			drawLine(&meshFrameBuffer, pz1, pz2, color);
			drawLine(&meshFrameBuffer, pz2, pz3, color);
			drawLine(&meshFrameBuffer, pz3, pz1, color);
		} else {
			meshFrameBuffer.setPixel(pz1.p.x, pz1.p.y, pz1.ndc_z, color);
			meshFrameBuffer.setPixel(pz2.p.x, pz2.p.y, pz2.ndc_z, color);
			meshFrameBuffer.setPixel(pz3.p.x, pz3.p.y, pz3.ndc_z, color);
		}
	}

	// glsl::vec4 clip = camera->view_projection_matrix * Vec4(worldPos, 1.0f);
	// if (clip.w <= 0.0f)
	// 	continue; // behind camera (simple reject)
	// frame_buffer.clear(0xFFFFFFFF);
	return true;
}

SDL_Texture* RT_Renderer::meshEndFrame() {
	if (!SDL_LockTexture(meshFrameTexture, nullptr, &pixels, &pitch)) {
		Logger::log(ERROR, "RT_Renderer: Unable to lock texture", SDL_GetError());
		return nullptr;	
	}

	uint8_t* dst = static_cast<uint8_t*>(pixels);
	const uint8_t* src = reinterpret_cast<const uint8_t*>(meshFrameBuffer.pixels);

	const int bytesPerPixel = 4;
	const int srcRowBytes = meshFrameBuffer.width * bytesPerPixel;

	for (int y = 0; y < meshFrameBuffer.height; ++y)
	{
		memcpy(
			dst + y * pitch,
			src + y * meshFrameBuffer.pitch * bytesPerPixel,
			srcRowBytes
		);
	}

	SDL_UnlockTexture(meshFrameTexture);
	SDL_RenderTexture(renderer, meshFrameTexture, NULL, NULL);
	SDL_RenderPresent(renderer);
	return meshFrameTexture;
}

// void RT_Renderer::renderTile(int x0, int y0, int w, int h, FrameBuffer& fb, World& world, Camera& camera)
void RT_Renderer::renderTile(int x0, int y0, int w, int h)
{
	for (int y = y0; y < y0 + h; ++y)
	{
		for (int x = x0; x < x0 + w; ++x)
		{
			Ray ray = appWin.getActiveCamera()->generateRay(x, y, appWin.width, appWin.height);
			Hit hit;
			hit.t = FLT_MAX;
			Colorf color(0.f,0.f,0.f,0.f);

			if (appWin.p_world->bvh.intersectTLAS(ray, hit))
			{
				// Простая шейдинг функция (например Lambert)
				// color = lambertShade(hit);
			}

			rtFrameBuffer.setPixel(x, y, color);
		}
	}
}
/*
void renderScene(Framebuffer& fb, Scene& scene, Camera& camera, int numThreads)
{
	const int tileSize = 16;
	std::vector<std::thread> threads;

	for (int ty = 0; ty < fb.height; ty += tileSize)
	{
		for (int tx = 0; tx < fb.width; tx += tileSize)
		{
			// Размер плитки (не выходим за границы)
			int w = std::min(tileSize, fb.width - tx);
			int h = std::min(tileSize, fb.height - ty);

			threads.emplace_back(renderTile, tx, ty, w, h, std::ref(fb), std::ref(scene), std::ref(camera));

			// Если потоков слишком много — join и очистка
			if (threads.size() >= (size_t)numThreads)
			{
				for (auto& t : threads) t.join();
				threads.clear();
			}
		}
	}

	// Join оставшиеся
	for (auto& t : threads) t.join();
}
*/