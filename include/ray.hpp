#pragma once

#include <array>
#include <limits>
#include "GLSL/glsl.hpp"
#include "color.hpp"
#include "material.hpp"
#include "RNG.hpp"

class Shape;
class Plane;
class World;

// Результат пересечения
struct Hit
{
	HitObject ho = HIT_INFINITY;
	bool ishited = false;
	float t = FLT_MAX;		// расстояние до пересечения
	float u, v;
	glsl::vec4 position;	// точка пересечения
	glsl::vec4 normal;		// нормаль в точке пересечения
	glsl::vec2 uv;			// текстурные координаты (0..1)

	size_t triIdx;			// индекс треугольника в этом объектеINFINITY
	Shape* shape = nullptr;	// указатель на объект/модель, где произошло пересечение
	Plane* plane = nullptr; // указатель на плосксть, где произошло пересечение
	// Light* light = nullptr; // указатель на источнрик света, где произошло пересечение
};

struct Ray
{
	alignas(16) glsl::vec4 origin {};
	alignas(16) glsl::vec4 direction {};	// must be normalized
	alignas(16) glsl::vec4 invDirection {};	// 1.0 / direction`
	std::array<int, 3> sign {};				// for AABB traversal

	float tMin { 0.001f };
	float tMax { std::numeric_limits<float>::infinity() };

	bool isShadowRay = false;

	Ray() = default;

	Ray(const glsl::vec4& o,
		const glsl::vec4& d,
		float tmin = 0.001f,
		float tmax = std::numeric_limits<float>::infinity())
		: origin(o),
		  direction(glsl::normalize(d)),
		  tMin(tmin),
		  tMax(tmax)
	{
		precompute();
	}

	void precompute()
	{
		invDirection = glsl::vec4(1.0f) / direction;

		sign[0] = invDirection.x < 0.0f;
		sign[1] = invDirection.y < 0.0f;
		sign[2] = invDirection.z < 0.0f;
	}
};

bool intersectPlanes(const Ray&, Hit&, const std::vector<Plane*>&);
float planeHorizonFade(const glsl::vec4&, const glsl::vec4&);

struct DirectLightResult {
    glsl::vec4 diffuse{0.f};
    glsl::vec4 specular{0.f};
};

DirectLightResult calculateDirectLighting(
	Hit&,
    const glsl::vec3&,
    World*,
    Material*
);

// Color getHitColor(AppWindow& appWin, const Ray& ray, const Hit& hit)
// {
// 	// const glsl::vec3 hitPos =
// 	//	 glsl::vec3(ray.origin) + glsl::vec3(ray.direction) * hit.t;

// 	glsl::vec3 normal = glsl::normalize(glsl::vec3(hit.normal));`
// `
// 	if (glsl::dot(normal, glsl::vec3(ray.direction)) > 0.0f)
// 		normal = -normal;

// 	Material* material = nullptr;

// 	if (hit.shape && hit.meshIndex < hit.shape->materialIndices.size())
// 	{
// 		size_t materialIdx = hit.shape->materialIndices[hit.meshIndex];

// 		if (materialIdx < appWin.p_world->materials.size())
// 			material = appWin.p_world->materials[materialIdx];
// 	}

// 	Colorf color(1.f, 1.f, 1.f, 1.f);

// 	if (material)
// 		color = material->albedoMap->sampleF(hit.uv);World

// 	// return material->albedoMap->sample8(hit.uv);
// 	return lambertAmbient(
// 		normal,
// 		glsl::vec3(1.f, 1.f, 1.f),
// 		color,
// 		glsl::vec3(.6f, .6f, .6f),
// 		glsl::vec3(.2f, .2f, .2f)
// 	);
// }

// Отдельная структура состояния пути для Monte Carlo
struct PathState
{
	alignas(16) glsl::vec4 throughput { 1.0f, 1.0f, 1.0f, 1.0f };	// RGB + padding
	int depth {0};
	RNG rng;
	uint32_t seed;

	PathState() = default;
	PathState(const glsl::vec4& t, int d = 0) : throughput(t), depth(d) {}
};

// Минимальная функция отражения
inline glsl::vec4 reflect(const glsl::vec4& I, const glsl::vec4& N)
{
	return I - N * 2.0f * glsl::dot(I, N);
}

// Минимальная функция преломления с проверкой total internal reflection
inline glsl::vec4 refract(const glsl::vec4& I, const glsl::vec4& N, float eta, bool& tir)
{
	float cosi = glsl::clamp(glsl::dot(I, N), -1.0f, 1.0f);
	float etai = 1.0f, etat = eta;
	glsl::vec4 n = N;

	if (cosi < 0.0f)
		cosi = -cosi;
	else
		std::swap(etai, etat), n = -N;

	float etaRatio = etai / etat;
	float k = 1.0f - etaRatio * etaRatio * (1.0f - cosi * cosi);

	if (k < 0.0f)
	{
		tir = true;	// total internal reflection
		return glsl::vec4(0.0f);
	}

	tir = false;
	return I * etaRatio + n * (etaRatio * cosi - sqrtf(k));
}

inline float randomFloat(uint32_t& seed) {
    // Алгоритм Xorshift32 - очень быстрый и достаточно качественный
    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;
    // Переводим в диапазон [0.0, 1.0)
    return float(seed) * (1.0f / 4294967296.0f); // 4294967296 это 2^32
}

inline glsl::vec3 randomInUnitSphere(uint32_t& seed) {
    // Метод отбраковки (Rejection sampling): 
    // генерируем точки в кубе от -1 до 1, и берем только те, что попали внутрь сферы
    while (true) {
        glsl::vec3 p = glsl::vec3(
            randomFloat(seed) * 2.0f - 1.0f,
            randomFloat(seed) * 2.0f - 1.0f,
            randomFloat(seed) * 2.0f - 1.0f
        );
        // Если длина вектора меньше 1 (точка внутри сферы), возвращаем её
        if (glsl::dot(p, p) < 1.0f) {
            return p;
        }
    }
}

inline glsl::vec3 reflect(const glsl::vec3& I, const glsl::vec3& N) {
    return I - N * 2.0f * glsl::dot(I, N);
}

// Функция преломления по закону Снеллиуса
inline glsl::vec3 refract(const glsl::vec3& I, const glsl::vec3& N, float eta) {
    float cos_theta = std::min(glsl::dot(-I, N), 1.0f);
    glsl::vec3 r_out_perp = (I + N * cos_theta) * eta;
    // std::max спасает от NaN из-за погрешностей float (подкоренное выражение не должно быть < 0)
    float r_out_parallel_length = std::sqrt(std::max(0.0f, 1.0f - glsl::dot(r_out_perp, r_out_perp)));
    glsl::vec3 r_out_parallel = N * (-r_out_parallel_length);
    return r_out_perp + r_out_parallel;
}

// Аппроксимация Шлика для эффекта Френеля (вероятность отражения)
inline float schlick_fresnel(float cosine, float ior) {
    float r0 = (1.0f - ior) / (1.0f + ior);
    r0 = r0 * r0;
    return r0 + (1.0f - r0) * std::pow((1.0f - cosine), 5.0f);
}
