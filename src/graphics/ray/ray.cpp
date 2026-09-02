#include <vector>
#include "ray.hpp"
#include "material.hpp"
#include "sampling.hpp"
#include "world.hpp"
#include "shape.hpp"

// ------------------ only for debug
inline glsl::vec4 lambertAmbient(
	const glsl::vec4& normal,
	const glsl::vec4& lightDir,
	const glsl::vec4& lightColor,
	const glsl::vec4& albedo,
	const glsl::vec4& ambient
)
{
	float NdotL = std::max(0.0f, dot(normal, lightDir));
	glsl::vec4 diffuse = albedo * lightColor * NdotL;
	glsl::vec4 color = diffuse + ambient * albedo;
	return color;

	// return Color::Colorf2Color(color);
	// return Color{
	//	 (Uint8)(std::clamp(color.x, 0.0f, 1.0f) * 255.0f),
	//	 (Uint8)(std::clamp(color.y, 0.0f, 1.0f) * 255.0f),
	//	 (Uint8)(std::clamp(color.z, 0.0f, 1.0f) * 255.0f),
	// 	0xFF
	// };
}
// ------------------

// Функция трассировки одного луча

glsl::vec4 sampleCosineHemisphere(
    const glsl::vec4& normal,
    RNG& rng)
{
    float u1 = rng.nextFloat();
    float u2 = rng.nextFloat();

    float r = std::sqrt(u1);
    float phi = 2.0f * M_PIf * u2;

    float x = r * std::cos(phi);
    float y = r * std::sin(phi);
    float z = std::sqrt(std::max(0.0f, 1.0f - u1));

    glsl::vec4 helper;

    if (std::fabs(normal.z) < 0.999f)
        helper = glsl::vec4(0.f, 0.f, 1.f, 0.f);
    else
        helper = glsl::vec4(0.f, 1.f, 0.f, 0.f);

    glsl::vec3 tangent = glsl::normalize(
        glsl::cross(helper, normal)
    );

    glsl::vec3 bitangent =
        glsl::cross(normal, tangent);

    glsl::vec3 result =
        tangent * x +
        bitangent * y +
        normal * z;

	result = glsl::normalize(result);

    return glsl::vec4(result, 0.0f);
}

glsl::vec4 traceRay(
	const Ray& ray,
	World* p_world,
	PathState path,
	int maxDepth)
{
	// constexpr float RAY_EPSILON = 1e-4f;
	Ray currentRay = ray;
	glsl::vec4 radiance(0.f);

	for (int bounce = 0; bounce < maxDepth; ++bounce)
	{
		Hit hit;

		bool hit_shape = p_world->bvh.intersectTLAS(currentRay, hit);
		bool hit_plane = intersectPlanes(currentRay, hit, p_world->planes);

		if ( !hit_shape && !hit_plane )
		{
			break; // луч ушёл в бесконечность или проблемы с BVH
		}

		Material* material;
		if (hit.shape)
			material = p_world->materials[hit.shape->materialIndices[hit.triIdx]];
		else if (hit.plane)
			material = p_world->materials[hit.plane->materialIdx];

		if (hit.shape && hit.shape->ho == HIT_LIGHT)
		{
			glsl::vec3 outgoingDirection =
				-glsl::vec3(currentRay.direction);

			float cosTheta = glsl::dot(
				glsl::vec3(hit.normal),
				outgoingDirection
			);

			// Попали в тыльную сторону излучателя
			if (cosTheta <= 0.0f)
				break;

			if (bounce == 0)
			{
				// Источник виден камерой только с лицевой стороны
				radiance +=
					material->visibleEmission *
					material->emissionIntensity;
			}
			else
			{
				float emissionFalloff = std::pow(
					cosTheta,
					material->emissionExponent
				);

				radiance +=
					path.throughput *
					material->lightingEmission *
					material->emissionIntensity *
					emissionFalloff;
			}

			break;
		}

		glsl::vec4 albedo = material->albedo;
		if (material->albedoMap)
			albedo = material->albedoMap->sampleF(hit.uv);

		// if (hit.plane) {
		// 	albedo *= planeHorizonFade(-currentRay.direction, hit.normal);
		// }
		
		if (bounce == 0)
		{
			radiance +=
			albedo *
			p_world->ambientColor *
			p_world->ambientStrength;
		}

		// Direct lighting
		radiance +=
			path.throughput *
			calculateDirectLighting(
				hit,
				albedo,
				p_world
			);

		switch (material->materialType)
		{
		case DIFFUSE:
		{
			// glsl::vec4 normal = hit.normal;

			// if (glsl::dot(normal, currentRay.direction) > 0.0f)
			// 	normal = -normal;

			// path.throughput *= albedo;
            // glsl::vec4 newDirection =
            //     sampleCosineHemisphere(normal, path.rng);

            // currentRay.origin = hit.position + normal * RAY_EPSILON;
            // currentRay.direction = newDirection;
            break;
		}
		case METAL:
		{
			break;
		}
		case MIRROR:
		{
			break;
		}
		case GLASS:
		{
			break;
		}
		default:
			return radiance;
		}

	}

	radiance.w = 1;
	return radiance;
}

		// // Эмиссия (с текстурой)
		// glsl::vec4 emission = material->emissive;
		// // if (material->emissiveMap)
		// // 	emission *= material->emissiveMap->sample(hit.uv);
		// radiance += path.throughput * emission;

		// // Цвет поверхности (с текстурой)
		// glsl::vec4 albedo = material->albedo;
		// // if (material->albedoMap)
		// // 	albedo *= material->albedoMap->sample(hit.uv);

		// glsl::vec4 newDir;

		// // Тип материала
		// if (material->metalness > 0.99f) // MIRROR
		// {
		// 	newDir = reflect(currentRay.direction, hit.normal);
		// 	path.throughput *= albedo;
		// }
		// else if (material->opacity < 1.0f) // DIELECTRIC
		// {
		// 	bool tir = false;
		// 	glsl::vec4 refrDir = refract(currentRay.direction, hit.normal, material->ior, tir);

		// 	float R0 = powf((1.0f - material->ior)/(1.0f + material->ior), 2.0f);
		// 	float cosi = glsl::clamp(glsl::dot(currentRay.direction, hit.normal), -1.f, 1.f);
		// 	float R = R0 + (1-R0)*powf(1-cosi,5.f);

		// 	if (tir || random01() < R)
		// 		newDir = reflect(currentRay.direction, hit.normal);
		// 	else
		// 		newDir = refrDir;

		// 	path.throughput *= albedo;
		// }
		// else // DIFFUSE
		// {
		// 	newDir = cosineSampleHemisphere(hit.normal);
		// 	path.throughput *= albedo;
		// }

		// // Обновляем луч для следующего bounce
		// currentRay = Ray(hit.position, newDir);
		// path.depth++;

		// // Russian roulette
		// if (path.depth > 3)
		// {
		// 	float q = glsl::maxComponent(path.throughput);
		// 	if (random01() > q) break;
		// 	path.throughput /= q;
		// }
