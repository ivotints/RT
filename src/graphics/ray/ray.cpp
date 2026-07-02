#include <vector>
#include "ray.hpp"
#include "material.hpp"
#include "sampling.hpp"
#include "bvh.hpp"
#include "shape.hpp"

// Простая структура материала
enum MaterialType { DIFFUSE, MIRROR, DIELECTRIC };

// Функция трассировки одного луча
glsl::vec4 traceRay(
	const Ray& ray,
	BVH* bvh,
	PathState state,
	int maxDepth)
{
	Ray currentRay = ray;
	glsl::vec4 radiance(0.f);

	for (int bounce = 0; bounce < maxDepth; ++bounce)
	{
		Hit hit;
		if (!bvh || !bvh->tlas || !bvh->intersectTLAS(currentRay, hit))
			break; // луч ушёл в бесконечность или проблемы с BVH

		// ERROR LEAK !!!!!
		Material* material = new Material(); // p_world->materials[hit.shape->materialIndices[hit.meshIndex]];

		// Эмиссия (с текстурой)
		glsl::vec4 emission = material->emissive;
		// if (material->emissiveMap)
		// 	emission *= material->emissiveMap->sample(hit.uv);
		radiance += state.throughput * emission;

		// Цвет поверхности (с текстурой)
		glsl::vec4 albedo = material->albedo;
		// if (material->albedoMap)
		// 	albedo *= material->albedoMap->sample(hit.uv);

		glsl::vec4 newDir;

		// Тип материала
		if (material->metalness > 0.99f) // MIRROR
		{
			newDir = reflect(currentRay.direction, hit.normal);
			state.throughput *= albedo;
		}
		else if (material->opacity < 1.0f) // DIELECTRIC
		{
			bool tir = false;
			glsl::vec4 refrDir = refract(currentRay.direction, hit.normal, material->ior, tir);

			float R0 = powf((1.0f - material->ior)/(1.0f + material->ior), 2.0f);
			float cosi = glsl::clamp(glsl::dot(currentRay.direction, hit.normal), -1.f, 1.f);
			float R = R0 + (1-R0)*powf(1-cosi,5.f);

			if (tir || random01() < R)
				newDir = reflect(currentRay.direction, hit.normal);
			else
				newDir = refrDir;

			state.throughput *= albedo;
		}
		else // DIFFUSE
		{
			newDir = cosineSampleHemisphere(hit.normal);
			state.throughput *= albedo;
		}

		// Обновляем луч для следующего bounce
		currentRay = Ray(hit.position, newDir);
		state.depth++;

		// Russian roulette
		if (state.depth > 3)
		{
			float q = glsl::maxComponent(state.throughput); // max(R,G,B)
			if (random01() > q) break;
			state.throughput /= q;
		}
	}

	return radiance;
}
