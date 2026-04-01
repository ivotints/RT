#include <algorithm>
#include <thread>
#include "GLSL/glsl.hpp"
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
	// rtFrameBuffer.clear();
}

RT_Renderer::~RT_Renderer()
{
	if (meshFrameTexture)
		SDL_DestroyTexture(meshFrameTexture);
	if (rtFrameTexture)
		SDL_DestroyTexture(meshFrameTexture);
	if (finalFrameTexture)
		SDL_DestroyTexture(finalFrameTexture);
	if (camera)
		delete camera;
}

// SDL_Texture* RT_Renderer::getMeshTexture() {
// 	return meshFrameTexture;
// }

FrameBuffer* RT_Renderer::getMeshFrameBuffer() {
	return &meshFrameBuffer;
}

FrameBuffer* RT_Renderer::getFinalFrameBuffer() {
	return &finalFrameBuffer;
}

SDL_Texture* RT_Renderer::getFrameTexture() {
	// return rtFrameTexture;
	return finalFrameTexture;
}

bool RT_Renderer::isValid() {

	return meshFrameTexture && rtFrameTexture && finalFrameTexture;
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
	resize_(renderer, &finalFrameTexture, &finalFrameBuffer);
	return true;
}

bool RT_Renderer::beginFrame(FrameBuffer& buffer) {
	buffer.clear();
	return true;
}

SDL_Texture* RT_Renderer::endFrame(SDL_Texture* texture, FrameBuffer& buffer) {
	if (!SDL_LockTexture(texture, nullptr, &pixels, &pitch)) {
		Logger::log(ERROR, "RT_Renderer: Unable to lock texture", SDL_GetError());
		return nullptr;	
	}

	uint8_t* dst = static_cast<uint8_t*>(pixels);
	const uint8_t* src = reinterpret_cast<const uint8_t*>(buffer.pixels);

	const int bytesPerPixel = 4;
	const int srcRowBytes = buffer.width * bytesPerPixel;

	for (int y = 0; y < buffer.height; ++y)
	{
		memcpy(
			dst + y * pitch,
			src + y * buffer.pitch * bytesPerPixel,
			srcRowBytes
		);
	}

	SDL_UnlockTexture(texture);
	return texture;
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
	size_t idx;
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

// ------------------ only for debug
Color lambertAmbient(
    const glsl::vec3& normal,
    const glsl::vec3& lightDir,
    const glsl::vec3& lightColor,
    const glsl::vec3& albedo,
    const glsl::vec3& ambient
)
{
    float NdotL = std::max(0.0f, dot(normal, lightDir));
    glsl::vec3 diffuse = albedo * lightColor * NdotL;
    glsl::vec3 color = diffuse + ambient * albedo;

	return Color{
        (Uint8)(std::clamp(color.x, 0.0f, 1.0f) * 255.0f),
        (Uint8)(std::clamp(color.y, 0.0f, 1.0f) * 255.0f),
        (Uint8)(std::clamp(color.z, 0.0f, 1.0f) * 255.0f),
		0xFF
    };
}
// ------------------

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
			Color pixelColor(0, 0, 0, 0);

			if (x == 642 && y == 362)
				Logger::log(INFO, "640 - 360");
			appWin.p_world->bvh.intersectTLAS(ray, hit);
			if (hit.ishited)
			{
				// Простая шейдинг функция (например Lambert)
				// color = lambertShade(hit);
				color = {1.f, 1.f, 1.f, 0.5f};
				pixelColor = lambertAmbient(hit.normal, glsl::vec3(1.f, 1.f, 1.f), color, glsl::vec3(.6f, .6f, .6f), glsl::vec3(.2f, .2f, .2f));
				
			}
			// if (x == 642 && y == 362) {
			// 	pixelColor = Color(0, 0, 0xFF, 0xFF);
			// }

			rtFrameBuffer.setPixel(x, y, pixelColor);
		}
	}
	// Logger::log(INFO, "Stop thread", str);
}

void RT_Renderer::renderScene(int numThreads)
{
	beginFrame(rtFrameBuffer);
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
	endFrame(rtFrameTexture, rtFrameBuffer);
}

bool RT_Renderer::blendFrame(FrameBuffer& dst, FrameBuffer& src) {
	if (dst.width != src.width || dst.height != src.height)
		return false;
	for (int i = 0; i < src.width * src.height; ++i) {
		Color src_c(src.pixels[i]);
		Color dst_c(dst.pixels[i]);

		float a = src_c.rgba.a / 255.0f;

		dst_c.rgba.r = (Uint8)(src_c.rgba.r * a + dst_c.rgba.r * (1.0f - a));
		dst_c.rgba.g = (Uint8)(src_c.rgba.g * a + dst_c.rgba.g * (1.0f - a));
		dst_c.rgba.b = (Uint8)(src_c.rgba.b * a + dst_c.rgba.b * (1.0f - a));
		dst_c.rgba.a = 255;
		dst.pixels[i] = dst_c.rgba.abgr;
	}
	return true;
}

bool RT_Renderer::renderFinal() {
	beginFrame(finalFrameBuffer);
	if (appWin.isFlagSet(AW_SHOW_RT)) {
		renderScene(THREADS);
		memcpy(
			finalFrameBuffer.pixels,
			rtFrameBuffer.pixels,
			rtFrameBuffer.width * rtFrameBuffer.height * sizeof(Uint32)
		);
	}

	if (appWin.isFlagSet(AW_SHOW_MESH)) {
		beginFrame(meshFrameBuffer);
		if (appWin.isFlagSet(DRAW_TLAS))
			drawTLAS(&appWin, appWin.p_world->bvh.tlas);
		traverseTLAS(appWin.p_world->bvh.tlas, &appWin);
		endFrame(meshFrameTexture, meshFrameBuffer);
		blendFrame(finalFrameBuffer, meshFrameBuffer);
	}

	endFrame(finalFrameTexture, finalFrameBuffer);

	return true;
}
