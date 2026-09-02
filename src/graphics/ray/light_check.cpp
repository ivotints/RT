#include <vector>
#include <algorithm>
#include "ray.hpp"
#include "world.hpp"
#include "shape.hpp"

glsl::vec4 calculateDirectLighting(
    Hit& hit,
    glsl::vec4& albedo,
    World* p_world)
{
    constexpr float RAY_EPSILON = 1e-4f;

    glsl::vec4 result(0.f);

    for (const Light* light : p_world->lights)
    {
        glsl::vec3 toLight =
            glsl::vec3(light->basis.coord - hit.position);

        float lightDistance =
            glsl::length(toLight);

		glsl::vec3 L = glsl::normalize( toLight );

		float NdotL = std::max(
            glsl::dot( glsl::vec3(hit.normal), L ),
            0.f
        );

        if (NdotL > FLT_EPSILON)
        {
            Ray shadowRay(
                hit.position +
                    hit.normal * RAY_EPSILON,
                glsl::vec4(L, 0.f)
            );

            Hit shadowHit;
            // shadowHit.t = FLT_MAX;

            bool hit_shape =
                p_world->bvh.intersectTLAS(
                    shadowRay,
                    shadowHit
                );

            bool hit_plane =
                intersectPlanes(
                    shadowRay,
                    shadowHit,
                    p_world->planes
                );

            bool blocked =
                (hit_shape || hit_plane) &&
                shadowHit.t < lightDistance - RAY_EPSILON;

            if (!blocked)
			{
				float referenceDistance = 150.0f;

				float attenuation =
					(referenceDistance * referenceDistance) /
					(lightDistance * lightDistance);

				attenuation = std::min(
					attenuation,
					1.0f
				);
				// float attenuation =
				// 	1.0f / (lightDistance * lightDistance);

				
				glsl::vec4 lightEnergy =
					Color::Color2Colorf(light->color) *
					light->ratio *
					attenuation;

				result +=
					albedo *
					lightEnergy *
					NdotL;
			}
        }
    }

	result.w = 1.f;

	// for (Shape* shape : p_w
	
	for (Shape* shape : p_world->emissionShapes)
	{
		Material* material =
			p_world->materials[shape->materialIdx];

		// Точка на поверхности с небольшим смещением,
		// чтобы shadow ray не пересёк саму поверхность.
		glsl::vec3 o =
			glsl::vec3(hit.position) +
			glsl::vec3(hit.normal) * RAY_EPSILON;


		// ============================================================
		// 1. ПРОВЕРКА ДИАГРАММЫ ИЗЛУЧЕНИЯ
		//
		// Проверяется относительно ЦЕНТРА источника.
		// Это принципиально: sample-точки не должны размывать
		// границу emissiveAngle.
		// ============================================================

		glsl::vec3 lightCenter =
			glsl::vec3(shape->basis.coord);

		// Направление ОТ источника К освещаемой поверхности.
		glsl::vec3 lightToSurface =
			glsl::normalize(o - lightCenter);

		// Нормаль / центральное направление излучения источника.
		glsl::vec3 emissionDirection =
			glsl::normalize(glsl::vec3(shape->basis.k));

		float cosEmission =
			glsl::dot(
				emissionDirection,
				lightToSurface
			);

		// Например для 45 градусов:
		//
		// cosEmissionAngle = cos(45°) = 0.7071
		//
		// Всё, что дальше 45° от k, источник не освещает.
		if (cosEmission < shape->cosEmissionAngle)
			continue;


		// ============================================================
		// 2. ИНТЕГРИРОВАНИЕ ПЛОЩАДИ ИСТОЧНИКА
		// ============================================================

		glsl::vec4 lightContribution(0.f);

		for (const glsl::vec4& sample4 : shape->vertices_w)
		{
			glsl::vec3 sample =
				glsl::vec3(sample4);

			// Направление ОТ поверхности К конкретной точке источника.
			glsl::vec3 toSample =
				sample - o;

			float sampleDistance =
				glsl::length(toSample);

			if (sampleDistance <= RAY_EPSILON)
				continue;

			toSample = toSample / sampleDistance;

			// ============================================================
			// 1. LAMBERT
			//
			// Каждая точка круглого источника имеет своё направление
			// относительно принимающей поверхности.
			// ============================================================

			float surfaceCosine =
				glsl::dot(
					glsl::vec3(hit.normal),
					toSample
				);

			if (surfaceCosine <= 0.f)
				continue;

			// ============================================================
			// 2. SHADOW RAY
			//
			// Проверяем видимость именно этой точки окружности.
			// ============================================================

			Ray shadowRay(
				glsl::vec4(o, 1.f),
				glsl::vec4(toSample, 0.f)
			);

			Hit shadowHit;
			shadowHit.t = FLT_MAX;
			shadowHit.ishited = false;

			bool hitShape =
				p_world->bvh.intersectTLAS(
					shadowRay,
					shadowHit
				);

			bool hitPlane =
				intersectPlanes(
					shadowRay,
					shadowHit,
					p_world->planes
				);

			bool blocked =
				(hitShape || hitPlane) &&
				shadowHit.t <
					sampleDistance - RAY_EPSILON;

			if (blocked)
				continue;

			// ============================================================
			// 3. ВКЛАД ЭТОЙ ТОЧКИ
			// ============================================================

			glsl::vec4 sampleContribution =
				material->lightingEmission *
				shape->emissiveStrength *
				surfaceCosine;

			// ============================================================
			// 4. БЕРЁМ МАКСИМАЛЬНЫЙ ВКЛАД
			//
			// Не суммируем.
			// Не усредняем.
			//
			// Если хотя бы одна точка окружности даёт сильный свет,
			// используем именно этот вклад.
			// ============================================================

			lightContribution.x =
				std::max(
					lightContribution.x,
					sampleContribution.x
				);

			lightContribution.y =
				std::max(
					lightContribution.y,
					sampleContribution.y
				);

			lightContribution.z =
				std::max(
					lightContribution.z,
					sampleContribution.z
				);

			lightContribution.w =
				std::max(
					lightContribution.w,
					sampleContribution.w
				);
		}

		// ============================================================
		// 5. МАТЕРИАЛ ПРИНИМАЮЩЕЙ ПОВЕРХНОСТИ
		// ============================================================

		result +=
			albedo *
			lightContribution;
	}

	result.w = 1.f;
    return result;
}

// glsl::vec4 calculateDirectLighting(
// 	Hit &hit,
// 	glsl::vec4 &albedo,
// 	World *p_world
// ) {
// 	for ( const Light* light : p_world->lights ) {
// 		glsl::vec3 L = glsl::normalize( glsl::vec3( light->basis.coord - hit.position ));

// 		float  NdotL = std::max( glsl::dot( glsl::vec3( hit.normal ), L ), 0.f );

// 		if (NdotL > FLT_EPSILON)
// 		{
// 			Ray ray = Ray( hit.position, glsl::vec4( L, 0.f ));
// 			bool hit_shape = p_world->bvh.intersectTLAS(ray, hit);
// 			bool hit_plane = intersectPlanes(ray, hit, p_world->planes);
// 			if (!hit_shape || !hit_plane)
// 			{
// 				-> мне думается тут надо еще проверить что ближе - точка пересечение с объектом или источнкик .... т.к. мы проверяем пересечение с направлением
// 			}
// 		}
		

// 	}
// 	return nullptr; // пока просто заглушка
// }
