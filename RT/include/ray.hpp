#pragma once

#include <array>
#include <limits>
#include "GLSL/glsl.hpp"

class Shape;

enum HitObject {HIT_INFINITY, HIT_SHAPE, HIT_PLANE};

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

	size_t meshIndex;		// индекс треугольника в этом объекте
	Shape* shape = nullptr;	// указатель на объект/модель, где произошло пересечение
};

struct Ray
{
	alignas(16) glsl::vec4 origin {};
	alignas(16) glsl::vec4 direction {};	// must be normalized
	alignas(16) glsl::vec4 invDirection {};	// 1.0 / direction
	std::array<int, 3> sign {};				// for AABB traversal

	float tMin { 0.001f };
	float tMax { std::numeric_limits<float>::infinity() };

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

// Отдельная структура состояния пути для Monte Carlo
struct PathState
{
	alignas(16) glsl::vec4 throughput { 1.0f, 1.0f, 1.0f, 0.0f };	// RGB + padding
	int depth {0};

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
