#include <algorithm>
#include <thread>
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
	rtFrameBuffer.clear();
}

RT_Renderer::~RT_Renderer()
{
	if (meshFrameTexture)
		SDL_DestroyTexture(meshFrameTexture);
	if (rtFrameTexture)
		SDL_DestroyTexture(meshFrameTexture);
	if (frameTexture)
		SDL_DestroyTexture(frameTexture);
	if (camera)
		delete camera;
}

SDL_Texture* RT_Renderer::getMeshTexture() {
	return meshFrameTexture;
}

FrameBuffer* RT_Renderer::getMeshFrameBuffer() {
	return &meshFrameBuffer;
}

SDL_Texture* RT_Renderer::getFrameTexture() {
	return frameTexture;
}

bool RT_Renderer::isValid() {

	return meshFrameTexture && rtFrameTexture && frameTexture;
}

inline void resize_(SDL_Renderer* renderer, SDL_Texture** texture, FrameBuffer* buffer = nullptr) {
	if (*texture)
		SDL_DestroyTexture(*texture);
	
	*texture = SDL_CreateTexture(
		renderer,
		PIXEL_FORMAT,
		SDL_TEXTUREACCESS_STREAMING,
		AppWindow::width,
		AppWindow::height
	);
	if (!*texture)
		Logger::log(ERROR, "RT_Renderer: Unable to create texture", SDL_GetError());
	if (buffer)
		buffer->create(AppWindow::width, AppWindow::height);
}

bool RT_Renderer::resize() {
	resize_(renderer, &meshFrameTexture, &meshFrameBuffer);
	resize_(renderer, &rtFrameTexture, &rtFrameBuffer);
	resize_(renderer, &frameTexture);
	return true;
}

bool RT_Renderer::meshBeginFrame() {
	meshFrameBuffer.clear();
	return true;
}

bool RT_Renderer::renderMesh(Shape* shape) {
	flags.resetFlag(FB_CHANGED);
	// return renderMesh(appWin, shape, 0, shape->mesh.size());
	drawShapeBLAS_Leaf(&appWin, shape, shape->blas);
	return true;
}

bool RT_Renderer::renderMesh(Shape* shape, size_t start, size_t count) {
	flags.resetFlag(FB_CHANGED);
	VectorI3 triangle;
	glsl::vec4 v1, v2, v3;
	glsl::vec3 ndc1, ndc2, ndc3;
	PointZ pz1, pz2, pz3;
	VectorI2 vi1, vi2, vi3;
	uint32_t idx;
	Uint32 color = SHAPE_COLOR;
	if (camera)
		delete camera;
	size_t fake_idx = 0;
	camera = new Camera(fake_idx);
	*camera = *appWin.getActiveCamera();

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
	// SDL_RenderTexture(renderer, meshFrameTexture, NULL, NULL);
	// SDL_RenderPresent(renderer);
	return meshFrameTexture;
}

bool RT_Renderer::rtBeginFrame() {
	rtFrameBuffer.clear();
	return true;
}

void RT_Renderer::renderTile(int x0, int y0, int w, int h)
{
	// std::string str;
	// str.append(std::to_string(x0));
	// str.append(":");
	// str.append(std::to_string(y0));
	// Logger::log(INFO, "Start thread", str);
	for (int y = y0; y < y0 + h; ++y)
	{
		for (int x = x0; x < x0 + w; ++x)
		{
			Ray ray = camera->generateRay(x, y, appWin.width, appWin.height);
			Hit hit;
			hit.t = FLT_MAX;
			hit.ishited = false;
			Colorf color(0.f,0.f,0.f,0.f);

			appWin.p_world->bvh.intersectTLAS(ray, hit);
			if (hit.ishited)
			{
				// Простая шейдинг функция (например Lambert)
				// color = lambertShade(hit);
				color = {1.f, 1.f, 1.f, 1.f};
			}

			rtFrameBuffer.setPixel(x, y, color);
		}
	}
	// Logger::log(INFO, "Stop thread", str);
}

void RT_Renderer::renderScene(int numThreads)
{
	rtBeginFrame();
	Logger::log(INFO, "Begin - rt render scene");
	flags.resetFlag(FB_CHANGED);
	const int tileSize = 16;
	std::vector<std::thread> threads;
	if (camera)
		delete camera;
	size_t fake_idx = 0;
	camera = new Camera(fake_idx);
	*camera = *appWin.getActiveCamera();

	for (int ty = 0; ty < rtFrameBuffer.height; ty += tileSize)
	{
		for (int tx = 0; tx < rtFrameBuffer.width; tx += tileSize)
		{
			// Размер плитки (не выходим за границы)
			int w = std::min(tileSize, rtFrameBuffer.width - tx);
			int h = std::min(tileSize, rtFrameBuffer.height - ty);

			threads.emplace_back(&RT_Renderer::renderTile, this, tx, ty, w, h);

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
	Logger::log(INFO, "End - rt render scene");
	rtEndFrame();
}

SDL_Texture* RT_Renderer::rtEndFrame() {
	if (!SDL_LockTexture(rtFrameTexture, nullptr, &pixels, &pitch)) {
		Logger::log(ERROR, "RT_Renderer: Unable to lock texture", SDL_GetError());
		return nullptr;	
	}

	uint8_t* dst = static_cast<uint8_t*>(pixels);
	const uint8_t* src = reinterpret_cast<const uint8_t*>(rtFrameBuffer.pixels);

	const int bytesPerPixel = 4;
	const int srcRowBytes = rtFrameBuffer.width * bytesPerPixel;

	for (int y = 0; y < rtFrameBuffer.height; ++y)
	{
		memcpy(
			dst + y * pitch,
			src + y * rtFrameBuffer.pitch * bytesPerPixel,
			srcRowBytes
		);
	}

	SDL_UnlockTexture(rtFrameTexture);
	// SDL_RenderTexture(renderer, rtFrameTexture, NULL, NULL);
	// SDL_RenderPresent(renderer);
	return rtFrameTexture;
}

bool RT_Renderer::renderFinal() {
	SDL_SetRenderTarget(renderer, frameTexture);

	// SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
	// SDL_RenderClear(renderer);

	if (appWin.isFlagSet(AW_SHOW_RT)) {
		// renderScene(16);
		SDL_RenderTexture(renderer, rtFrameTexture, NULL, NULL);
		SDL_SetTextureBlendMode(meshFrameTexture, SDL_BLENDMODE_BLEND);
	}

	if (appWin.isFlagSet(AW_SHOW_MESH)) {
		meshBeginFrame();
		appWin.p_world->bvh.build(appWin.p_world->shapes, appWin.p_world->shapesIndices);
		if (appWin.isFlagSet(DRAW_TLAS))
			drawTLAS(&appWin, appWin.p_world->bvh.tlas);
		traverseTLAS(appWin.p_world->bvh.tlas, &appWin);
		SDL_RenderTexture(renderer, meshFrameTexture, NULL, NULL);
		meshEndFrame();
	}

	SDL_SetRenderTarget(renderer, NULL);

	SDL_RenderTexture(renderer, frameTexture, NULL, NULL);
	SDL_RenderPresent(renderer);

	return true;
}
