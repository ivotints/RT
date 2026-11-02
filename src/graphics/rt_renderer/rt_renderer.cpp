#include <algorithm>
#include <cmath>
#include <thread>
#include <atomic>
#include "GLSL/glsl.hpp"
#include "rt_renderer.hpp"
#include "app_window.hpp"
#include "camera.hpp"
#include "ray.hpp"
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
		SDL_DestroyTexture(rtFrameTexture);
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

// namespace {

// constexpr float kShadowBias = 0.001f;
// constexpr int kMaxRayDepth = 6;

// glsl::vec3 getAlbedo(const Shape* shape) {
// 	(void)shape;
// 	// if (shape && shape->material)
// 	// 	return glsl::vec3(shape->material->albedo);
// 	return colorToVec3(shape->color);
// }

// glsl::vec3 getEmissive(const Shape* shape) {
// 	(void)shape;
// 	// if (shape && shape->material)
// 	// 	return glsl::vec3(shape->material->emissive);
// 	return glsl::vec3(0.0f);
// }

// glsl::vec3 shadeLocalLighting(AppWindow& appWin, const Hit& hit, const glsl::vec3& hitPos, const glsl::vec3& normal)
// {
// 	const glsl::vec3 albedo = getAlbedo(hit.shape);
// 	const glsl::vec3 emissive = getEmissive(hit.shape);
// 	glsl::vec3 ambient(0.0f);
// 	glsl::vec3 direct(0.0f);

// 	for (Light* light : appWin.p_world->lights)
// 	{
// 		if (!light || light->ratio <= 0.0f)
// 			continue;

// 		const glsl::vec3 lightColor = colorToVec3(light->color) * light->ratio;

// 		if (light->type == ObjectType::AMBIANCE)
// 		{
// 			ambient += lightColor;
// 			continue;
// 		}

// 		glsl::vec3 lightDir(0.0f);
// 		float maxDist = FLT_MAX;
// 		float attenuation = 1.0f;

// 		if (light->type == ObjectType::DIRECT)
// 		{
// 			const glsl::vec3 toLight = glsl::vec3(light->basis.coord) - hitPos;
// 			const float dist = glsl::length(toLight);
// 			if (dist <= kShadowBias)
// 				continue;
// 			lightDir = toLight / dist;
// 			maxDist = dist;
// 			attenuation = 1.0f / (1.0f + dist * dist);
// 		}
// 		else if (light->type == ObjectType::PARALLEL)
// 		{
// 			lightDir = -glsl::normalize(glsl::vec3(light->basis.j));
// 		}
// 		else
// 		{
// 			continue;
// 		}

// 		Ray shadowRay(
// 			glsl::vec4(hitPos + normal * kShadowBias, 1.0f),
// 			glsl::vec4(lightDir, 0.0f),
// 			kShadowBias,
// 			maxDist
// 		);
// 		Hit shadowHit;
// 		shadowHit.t = maxDist;
// 		shadowHit.ishited = false;
// 		appWin.p_world->bvh.intersectTLAS(shadowRay, shadowHit);

// 		float transmission = 1.0f;  // Assume full light transmission by default
// 		if (shadowHit.ishited)
// 		{
// 			// Check if the blocking object is transparent (glass/dielectric)
// 			Material* hitMaterial = appWin.p_world->materials[shadowHit.shape->materialIndices[shadowHit.meshIndex]];
// 			if (hitMaterial && (hitMaterial->opacity < 0.999f || hitMaterial->ior > 1.0f))
// 			{
// 				// Light diffracts through glass: transmission = 1 - opacity
// 				transmission = 1.0f - std::clamp(hitMaterial->opacity, 0.0f, 1.0f);
// 			}
// 			else
// 			{
// 				// Opaque object completely blocks light
// 				continue;
// 			}
// 		}

// 		const float nDotL = std::max(0.0f, glsl::dot(normal, lightDir));
// 		direct += albedo * lightColor * attenuation * nDotL * transmission;
// 	}

// 	return direct + albedo * ambient + emissive;
// }

// glsl::vec3 shadeLocalLighting(
// 	AppWindow& appWin,
// 	const Hit& hit,
// 	const glsl::vec3& hitPos,
// 	const glsl::vec3& normal
// )
// {
// 	const glsl::vec3 albedo = getAlbedo(hit.shape);
// 	const glsl::vec3 emissive = getEmissive(hit.shape);

// 	glsl::vec3 ambient(0.0f);
// 	glsl::vec3 direct(0.0f);

// 	for (Light* light : appWin.p_world->lights)
// 	{
// 		if (!light || light->ratio <= 0.0f)
// 			continue;

// 		const glsl::vec3 lightColor =
// 			colorToVec3(light->color) * light->ratio;

// 		if (light->type == ObjectType::AMBIANCE)
// 		{
// 			ambient += lightColor;
// 			continue;
// 		}

// 		glsl::vec3 lightDir(0.0f);
// 		float maxDist = FLT_MAX;
// 		float attenuation = 1.0f;

// 		if (light->type == ObjectType::DIRECT)
// 		{
// 			const glsl::vec3 toLight =
// 				glsl::vec3(light->basis.coord) - hitPos;

// 			const float dist = glsl::length(toLight);

// 			if (dist <= kShadowBias)
// 				continue;

// 			lightDir = toLight / dist;
// 			maxDist = dist;

// 			// Для дебага лучше оставить 1.0f.
// 			// Потом можно вернуть физическое затухание.
// 			attenuation = 1.0f;
// 			// attenuation = 1.0f / (1.0f + dist * dist);
// 		}
// 		else if (light->type == ObjectType::PARALLEL)
// 		{
// 			lightDir = -glsl::normalize(glsl::vec3(light->basis.j));
// 		}
// 		else
// 		{
// 			continue;
// 		}

// 		const float nDotL =
// 			std::max(0.0f, glsl::dot(normal, lightDir));

// 		if (nDotL <= 0.0f)
// 			continue;

// 		Ray shadowRay(
// 			glsl::vec4(hitPos + normal * kShadowBias, 1.0f),
// 			glsl::vec4(lightDir, 0.0f),
// 			kShadowBias,
// 			maxDist
// 		);

// 		Hit shadowHit;
// 		shadowHit.t = maxDist;
// 		shadowHit.ishited = false;

// 		appWin.p_world->bvh.intersectTLAS(shadowRay, shadowHit);

// 		float transmission = 1.0f;

// 		if (shadowHit.ishited)
// 		{
// 			Material* shadowMaterial = nullptr;

// 			if (shadowHit.shape &&
// 				shadowHit.meshIndex < shadowHit.shape->materialIndices.size())
// 			{
// 				size_t matIdx =
// 					shadowHit.shape->materialIndices[shadowHit.meshIndex];

// 				if (matIdx < appWin.p_world->materials.size())
// 					shadowMaterial = appWin.p_world->materials[matIdx];
// 			}

// 			if (shadowMaterial && shadowMaterial->opacity < 0.999f)
// 			{
// 				transmission =
// 					1.0f - std::clamp(shadowMaterial->opacity, 0.0f, 1.0f);
// 			}
// 			else
// 			{
// 				continue;
// 			}
// 		}

// 		direct += albedo * lightColor * attenuation * nDotL * transmission;
// 	}

// 	return direct + albedo * ambient + emissive;
// }

// glsl::vec3 traceColor(AppWindow& appWin, const Ray& ray, int depth)
// {
// 	if (depth <= 0)
// 		return glsl::vec3(0.0f);

// 	Hit hit;
// 	hit.t = FLT_MAX;
// 	hit.ishited = false;
// 	appWin.p_world->bvh.intersectTLAS(ray, hit);
// 	if (!hit.ishited || !hit.shape)
// 		return glsl::vec3(0.0f);

// 	const glsl::vec3 hitPos = glsl::vec3(ray.origin) + glsl::vec3(ray.direction) * hit.t;
// 	glsl::vec3 normal = glsl::normalize(glsl::vec3(hit.normal));
// 	if (glsl::dot(normal, glsl::vec3(ray.direction)) > 0.0f)
// 		normal = -normal;

// 	Material* material = appWin.p_world->materials[hit.shape->materialIndices[hit.meshIndex]];
// 	if (!material)
// 		return shadeLocalLighting(appWin, hit, hitPos, normal);

// 	if (material->opacity < 0.999f || material->ior > 1.0f)
// 	{
// 		const glsl::vec3 surfaceColor = shadeLocalLighting(appWin, hit, hitPos, normal);
// 		const glsl::vec3 albedo = getAlbedo(hit.shape);
// 		const float ior = std::max(1.0f, material->ior);
// 		const float cosTheta = std::clamp(-glsl::dot(glsl::vec3(ray.direction), normal), 0.0f, 1.0f);
// 		const float r0 = std::pow((1.0f - ior) / (1.0f + ior), 2.0f);
// 		const float fresnel = r0 + (1.0f - r0) * std::pow(1.0f - cosTheta, 5.0f);

// 		const glsl::vec3 reflectionDir = glsl::normalize(glsl::vec3(reflect(ray.direction, glsl::vec4(normal, 0.0f))));
// 		const Ray reflectionRay(
// 			glsl::vec4(hitPos + normal * kShadowBias, 1.0f),
// 			glsl::vec4(reflectionDir, 0.0f),
// 			kShadowBias
// 		);

// 		bool tir = false;
// 		const glsl::vec4 refractionDir4 = refract(ray.direction, glsl::vec4(normal, 0.0f), ior, tir);
// 		const glsl::vec3 refractionDir = glsl::normalize(glsl::vec3(refractionDir4));
// 		const Ray refractionRay(
// 			glsl::vec4(hitPos - normal * kShadowBias, 1.0f),
// 			glsl::vec4(refractionDir, 0.0f),
// 			kShadowBias
// 		);

// 		const glsl::vec3 reflectionColor = traceColor(appWin, reflectionRay, depth - 1);
// 		const glsl::vec3 refractionColor = tir ? glsl::vec3(0.0f) : traceColor(appWin, refractionRay, depth - 1);
// 		const float transmission = 1.0f - std::clamp(material->opacity, 0.0f, 1.0f);

// 		return surfaceColor * material->opacity * 0.25f
// 			+ reflectionColor * fresnel
// 			+ refractionColor * (1.0f - fresnel) * transmission * albedo;
// 	}

// 	// Metallic / mirror reflection support
// 	if (material->metalness > 0.001f)
// 	{
// 		const glsl::vec3 surfaceColor = shadeLocalLighting(appWin, hit, hitPos, normal);
// 		const glsl::vec3 albedo = getAlbedo(hit.shape);

// 		const glsl::vec3 reflectionDir = glsl::normalize(glsl::vec3(reflect(ray.direction, glsl::vec4(normal, 0.0f))));
// 		const Ray reflectionRay(
// 			glsl::vec4(hitPos + normal * kShadowBias, 1.0f),
// 			glsl::vec4(reflectionDir, 0.0f),
// 			kShadowBias
// 		);

// 		const glsl::vec3 reflectionColor = traceColor(appWin, reflectionRay, depth - 1);

// 		// Mix local shading with reflection based on metalness. Metals tint reflections by albedo.
// 		return surfaceColor * (1.0f - material->metalness) + reflectionColor * material->metalness * albedo;
// 	}

// 	return shadeLocalLighting(appWin, hit, hitPos, normal);
// }

// glsl::vec3 traceColor(AppWindow& appWin, const Ray& ray, int depth)
// {
// 	if (depth <= 0)
// 		return glsl::vec3(0.0f);

// 	Hit hit;
// 	hit.t = FLT_MAX;
// 	hit.ishited = false;

// 	appWin.p_world->bvh.intersectTLAS(ray, hit);

// 	if (!hit.ishited || !hit.shape) {
// 		return glsl::vec3(0.0f);
// 	}

// 	const glsl::vec3 hitPos =
// 		glsl::vec3(ray.origin) + glsl::vec3(ray.direction) * hit.t;

// 	glsl::vec3 normal = glsl::normalize(glsl::vec3(hit.normal));

// 	if (glsl::dot(normal, glsl::vec3(ray.direction)) > 0.0f)
// 		normal = -normal;

// 	Material* material =
// 		appWin.p_world->materials[hit.shape->materialIndices[hit.meshIndex]];

// 	if (!material)
// 		return shadeLocalLighting(appWin, hit, hitPos, normal);

// 	const glsl::vec3 localColor =
// 		shadeLocalLighting(appWin, hit, hitPos, normal);

// 	const glsl::vec3 albedo = getAlbedo(hit.shape);

// 	const bool isTransparent = material->opacity < 0.999f;
// 	const bool isMetal = material->metalness > 0.001f;

// 	if (isTransparent)
// 	{
// 		const float opacity =
// 			std::clamp(material->opacity, 0.0f, 1.0f);

// 		const float transmission = 1.0f - opacity;

// 		const float ior =
// 			std::max(1.0f, material->ior);

// 		const float cosTheta =
// 			std::clamp(-glsl::dot(glsl::vec3(ray.direction), normal), 0.0f, 1.0f);

// 		const float r0 =
// 			std::pow((1.0f - ior) / (1.0f + ior), 2.0f);

// 		const float fresnel =
// 			r0 + (1.0f - r0) * std::pow(1.0f - cosTheta, 5.0f);

// 		const glsl::vec3 reflectionDir =
// 			glsl::normalize(glsl::vec3(reflect(ray.direction, glsl::vec4(normal, 0.0f))));

// 		Ray reflectionRay(
// 			glsl::vec4(hitPos + normal * kShadowBias, 1.0f),
// 			glsl::vec4(reflectionDir, 0.0f),
// 			kShadowBias
// 		);

// 		bool tir = false;

// 		const glsl::vec4 refractionDir4 =
// 			refract(ray.direction, glsl::vec4(normal, 0.0f), ior, tir);

// 		const glsl::vec3 reflectionColor =
// 			traceColor(appWin, reflectionRay, depth - 1);

// 		glsl::vec3 refractionColor{0.0f};

// 		if (!tir)
// 		{
// 			const glsl::vec3 refractionDir =
// 				glsl::normalize(glsl::vec3(refractionDir4));

// 			Ray refractionRay(
// 				glsl::vec4(hitPos - normal * kShadowBias, 1.0f),
// 				glsl::vec4(refractionDir, 0.0f),
// 				kShadowBias
// 			);

// 			refractionColor = traceColor(appWin, refractionRay, depth - 1);
// 		}

// 		return localColor * opacity
// 			 + reflectionColor * fresnel
// 			 + refractionColor * (1.0f - fresnel) * transmission;
// 	}

// 	if (isMetal)
// 	{
// 		const glsl::vec3 reflectionDir =
// 			glsl::normalize(glsl::vec3(reflect(ray.direction, glsl::vec4(normal, 0.0f))));

// 		Ray reflectionRay(
// 			glsl::vec4(hitPos + normal * kShadowBias, 1.0f),
// 			glsl::vec4(reflectionDir, 0.0f),
// 			kShadowBias
// 		);

// 		const glsl::vec3 reflectionColor =
// 			traceColor(appWin, reflectionRay, depth - 1);

// 		return localColor * (1.0f - material->metalness)
// 			 + reflectionColor * material->metalness * albedo;
// 	}

// 	return localColor;
// }

// } // namespace

glsl::vec4 traceRay(const Ray&, World*, PathState);

inline uint32_t initPixelSeed(int x, int y, int width) {
    // Получаем уникальный номер пикселя на экране (от 0 до width*height)
    uint32_t state = x + y * width; 
    
    // Перемешиваем биты (алгоритм PCG Hash)
    state = state * 747796405u + 2891336453u;
    uint32_t word = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
    return (word >> 22u) ^ word;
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
			// Ray ray = camera->generateRay(x, y, appWin.width, appWin.height);
			Hit hit;
			hit.t = FLT_MAX;
			hit.ishited = false;
			PathState pathState;
			// Инициализируем seed для конкретного пикселя
            pathState.seed = initPixelSeed(x, y, appWin.width);
			Colorf color(0.f,0.f,0.f,0.f);
			Color pixelColor(0, 0, 0, 0);

			Colorf pixelColorAcc(0.f, 0.f, 0.f, 0.f);

			for (int s = 0; s < appWin.p_world->samples; ++s) {
				// ВАЖНО: seed должен зависеть от номера сэмпла 's', 
				// чтобы все лучи полетели в разные стороны!
				pathState.seed = initPixelSeed(x, y + s * 1337, appWin.width); 
				
				// Чуть-чуть смещаем луч для сглаживания краев (Anti-Aliasing)
				float jitterX = randomFloat(pathState.seed) - 0.5f;
				float jitterY = randomFloat(pathState.seed) - 0.5f;
				Ray ray = camera->generateRay(x + jitterX, y + jitterY, appWin.width, appWin.height);
				
				pathState.throughput = glsl::vec4(1.0f);
				// pixelColorAcc += traceRay(ray, appWin.p_world, pathState, MAX_DEPTH);
				glsl::vec4 rayColor = traceRay(ray, appWin.p_world, pathState);

				// УБИЙЦА СВЕТЛЯЧКОВ (Radiance Clamping)
				// Не даем одному случайному лучу принести неадекватное количество энергии
				float maxRadiance = 10.0f; // Порог яркости (можно настроить от 5.0 до 20.0)
				rayColor.x = std::min(rayColor.x, maxRadiance);
				rayColor.y = std::min(rayColor.y, maxRadiance);
				rayColor.z = std::min(rayColor.z, maxRadiance);

				pixelColorAcc += rayColor; // Накапливаем уже безопасный цвет
			}

			// Усредняем
			pixelColorAcc = pixelColorAcc * (1.0f / this->appWin.p_world->samples);
			pixelColor = Color::Colorf2Color(pixelColorAcc);


			// TODO remove
			// if (x == 642 && y == 362)
			// 	Logger::log(INFO, "640 - 360 (renderTile)");
			// color = traceRay(ray, appWin.p_world, pathState, MAX_DEPTH);
			// appWin.p_world->bvh.intersectTLAS(ray, hit);
			// if (hit.ishited)
			// {
			// 	// switch(hit.shape->materialIndices) {

			// 	// }
			// 	// Простая шейдинг функция (например Lambert)
			// 	// color = lambertShade(hit);
			// 	// color = {1.f, 1.f, 1.f, 0.5f};
			// 	// pixelColor = lambertAmbient(hit.normal, glsl::vec3(1.f, 1.f, 1.f), color, glsl::vec3(.6f, .6f, .6f), glsl::vec3(.2f, .2f, .2f));
			// 	pixelColor = getHitColor(appWin, ray, hit);
			// }

			// if (hit.ishited)
				// pixelColor = Color::Colorf2Color(color);
				// pixelColor = lambertAmbient(hit.normal, glsl::vec4(1.f, 1.f, 1.f, 0.f), color, glsl::vec4(.6f, .6f, .6f, 1.f), glsl::vec4(.2f, .2f, .2f, .0f));
			
			rtFrameBuffer.setPixel(x, y, pixelColor);
			// Ray ray = camera->generateRay(x, y, appWin.width, appWin.height);
			// const glsl::vec3 shaded = traceColor(appWin, ray, kMaxRayDepth);
			// Color pixelColor = vec3ToColor(shaded);

			// rtFrameBuffer.setPixel(x, y, pixelColor);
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
    
    if (camera)
        delete camera;
    size_t fake_idx = 0;
    camera = new Camera(fake_idx);
    *camera = *appWin.getActiveCamera();

    // 1. Считаем общее количество тайлов по сетке
    int numTilesX = (rtFrameBuffer.width + tileSize - 1) / tileSize;
    int numTilesY = (rtFrameBuffer.height + tileSize - 1) / tileSize;
    int totalTiles = numTilesX * numTilesY;

    // 2. Атомарный счетчик для безопасной выдачи тайлов потокам
    std::atomic<int> nextTileIndex{0};

    // 3. Лямбда-функция работника. Потоки будут выполнять этот цикл.
    auto worker = [&]() {
        while (true) {
            // Атомарно получаем индекс текущего тайла и увеличиваем счетчик для следующего потока
            int tileIndex = nextTileIndex.fetch_add(1);
            
            if (tileIndex >= totalTiles) {
                break; // Все тайлы распределены, поток завершает работу
            }

            // Вычисляем координаты тайла из линейного индекса
            int tileX = tileIndex % numTilesX;
            int tileY = tileIndex / numTilesX;

            int tx = tileX * tileSize;
            int ty = tileY * tileSize;

            int w = std::min(tileSize, rtFrameBuffer.width - tx);
            int h = std::min(tileSize, rtFrameBuffer.height - ty);

            // Рендерим тайл
			Logger::log(DEBUG, "Render tile #" + tileIndex);
            this->renderTile(tx, ty, w, h);
        }
    };

    // 4. Запускаем ровно numThreads потоков
    std::vector<std::thread> threads;
    for (int i = 1; i <= numThreads; ++i) {
        threads.emplace_back(worker);
    }

    // 5. Ждем завершения всех потоков (они завершатся, когда nextTileIndex >= totalTiles)
    for (auto& t : threads) {
        t.join();
    }

    Logger::log(INFO, "End - rt render scene");
    endFrame(rtFrameTexture, rtFrameBuffer);
}

// void RT_Renderer::renderScene(int numThreads)
// {
// 	beginFrame(rtFrameBuffer);
// 	Logger::log(INFO, "Begin - rt render scene");
// 	flags.resetFlag(FB_CHANGED);
// 	const int tileSize = 16;
// 	std::vector<std::thread> threads;
// 	if (camera)
// 		delete camera;
// 	size_t fake_idx = 0;
// 	camera = new Camera(fake_idx);
// 	*camera = *appWin.getActiveCamera();

// 	for (int ty = 0; ty < rtFrameBuffer.height; ty += tileSize)
// 	{
// 		for (int tx = 0; tx < rtFrameBuffer.width; tx += tileSize)
// 		{
// 			// Размер плитки (не выходим за границы)
// 			int w = std::min(tileSize, rtFrameBuffer.width - tx);
// 			int h = std::min(tileSize, rtFrameBuffer.height - ty);

// 			threads.emplace_back(&RT_Renderer::renderTile, this, tx, ty, w, h);

// 			// Если потоков слишком много — join и очистка
// 			if (threads.size() >= (size_t)numThreads)
// 			{
// 				for (auto& t : threads) t.join();
// 				threads.clear();
// 			}
// 		}
// 	}

// 	// Join оставшиеся
// 	for (auto& t : threads) t.join();
// 	Logger::log(INFO, "End - rt render scene");
// 	endFrame(rtFrameTexture, rtFrameBuffer);
// }

bool RT_Renderer::blendFrame(FrameBuffer& dst, FrameBuffer& src) {
	if (dst.width != src.width || dst.height != src.height)
		return false;
	for (int i = 0; i < src.width * src.height; ++i) {
		// TODO remove
		// if (i == src.width * (src.height / 4 * 3) + 630)
		// 		Logger::log(INFO, "640 - 360 (blendFrame)");
		Color src_c(src.pixels[i]);
		Color dst_c(dst.pixels[i]);

		float a = src_c.rgba.a / 255.0f;

		dst_c.rgba.r = (Uint8)(src_c.rgba.r * a + dst_c.rgba.r * (1.0f - a));
		dst_c.rgba.g = (Uint8)(src_c.rgba.g * a + dst_c.rgba.g * (1.0f - a));
		dst_c.rgba.b = (Uint8)(src_c.rgba.b * a + dst_c.rgba.b * (1.0f - a));
		dst_c.rgba.a = 255;
		dst.pixels[i] = dst_c.rgba.abgr;
		// TODO remove
		// if (i == src.width * (src.height / 4 * 3) + 630) {
		// 		dst.pixels[i] = 0xFF00FFFF;
		// }
	}
	return true;
}

bool RT_Renderer::renderFinal() {
	beginFrame(finalFrameBuffer);
	if (appWin.isFlagSet(AW_SHOW_RT)) {
		renderScene(this->appWin.p_world->threads_N);
		appWin.resetFlag(AW_SHOW_RT);
	}
	memcpy(
		finalFrameBuffer.pixels,
		rtFrameBuffer.pixels,
		rtFrameBuffer.width * rtFrameBuffer.height * sizeof(Uint32)
	);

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
