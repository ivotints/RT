#include <algorithm>
#include <cmath>
#include <vector>
#include "ray.hpp"
#include "material.hpp"
#include "sampling.hpp"
#include "world.hpp"
#include "shape.hpp"

namespace {

// ---------------------------------------------------------------------------
// Glare tuning
// ---------------------------------------------------------------------------
constexpr float SUN_ANGULAR_RADIUS = 0.0093f;  // rad
constexpr float MIN_HALO_SIGMA     = 0.006f;   // rad, keeps far lights visible
constexpr float HALO_SIGMA_SCALE   = 2.5f;     // halo width relative to light size
constexpr float CORE_SIGMA_SCALE   = 0.2f;     // core width relative to halo
constexpr float HALO_WEIGHT        = 4.0f;
constexpr float CORE_WEIGHT        = 12.0f;
// exp(-18) ~ 1.5e-8: beyond 6 sigma the glare is invisible, skip the exp() calls
constexpr float GLARE_CUTOFF_SIGMAS_SQ = 36.0f;

// Glare for lights seen directly by the camera ray.
// hitAny   - the primary ray hit a shape or a plane (hit.t is valid only then)
glsl::vec4 visibleLightGlare(
	const Ray& ray,
	bool hitAny,
	const Hit& hit,
	const World* world)
{
	glsl::vec4 glare(0.0f);
	const glsl::vec3 rayDirection =
		glsl::normalize(glsl::vec3(ray.direction));

	for (const Light* light : world->lights)
	{
		if (!light)
			continue;

		glsl::vec3 sourceDirection;
		float angularRadius;
		float sourceIntensity;

		if (light->type == ObjectType::DIRECT)
		{
			const glsl::vec3 toLight =
				glsl::vec3(light->basis.coord - ray.origin);
			const float distance = glsl::length(toLight);
			if (distance <= light->radius)
				continue;

			// Cheap rejection of the cone before doing any other work.
			sourceDirection = toLight / distance;
			const float alignment = glsl::dot(rayDirection, sourceDirection);
			if (alignment <= 0.0f)
				continue; // light is behind the camera

			// Occlusion: something closer than the light's near surface.
			if (hitAny && hit.t < distance - light->radius)
			{
				bool hitThisLight = false;
				if (hit.plane && hit.plane->type == ObjectType::SPHERE_PLANE)
				{
					const glsl::vec3 d = glsl::vec3(
						hit.plane->basis.coord - light->basis.coord);
					hitThisLight = glsl::dot(d, d) <= 0.01f * 0.01f;
				}
				if (!hitThisLight)
					continue;
			}

			angularRadius = std::atan(light->radius / distance);

			// Windowed inverse-square falloff, reaches 0 at influenceRadius.
			const float ratio = distance / light->influenceRadius;
			const float ratio2 = ratio * ratio;
			const float window = std::max(1.0f - ratio2 * ratio2, 0.0f);
			if (window <= 0.0f)
				continue;
			// NOTE: influenceRadius is used as a lower clamp on d^2 on purpose
			// (keeps near lights from blowing out). Tune via this expression.
			const float denom = std::max(distance * distance, light->influenceRadius);
			sourceIntensity = light->ratio * window * window / denom;
		}
		else if (light->type == ObjectType::PARALLEL)
		{
			if (hitAny)
				continue; // sun is only visible in the sky

			sourceDirection = -glsl::normalize(light->basis.forward);
			angularRadius   = SUN_ANGULAR_RADIUS;
			sourceIntensity = light->ratio;
		}
		else
			continue;

		// 2(1 - cos t) ~= t^2 for small t; avoids acos.
		const float alignment = std::clamp(
			glsl::dot(rayDirection, sourceDirection), -1.0f, 1.0f);
		const float angleSquared = 2.0f * (1.0f - alignment);

		const float haloSigma = std::max(angularRadius * HALO_SIGMA_SCALE, MIN_HALO_SIGMA);
		const float haloVar2  = 2.0f * haloSigma * haloSigma;

		if (angleSquared > GLARE_CUTOFF_SIGMAS_SQ * haloSigma * haloSigma)
			continue;

		const float coreSigma = haloSigma * CORE_SIGMA_SCALE;
		const float halo = std::exp(-angleSquared / haloVar2);
		const float core = std::exp(-angleSquared / (2.0f * coreSigma * coreSigma));

		const glsl::vec4 lightColor =
			Color::Color2Colorf(light->color) * sourceIntensity;
		glare += lightColor * (halo * HALO_WEIGHT + core * CORE_WEIGHT);
	}

	return glare;
}

// Cosine-weighted hemisphere sample around n (pdf = cos/pi).
template <class Seed>
glsl::vec3 cosineSampleHemisphere(const glsl::vec3& n, Seed& seed)
{
	const float r1 = randomFloat(seed);
	const float r2 = randomFloat(seed);

	const float sr  = std::sqrt(r2);
	const float phi = 2.0f * M_PIf * r1;
	const float x = std::cos(phi) * sr;
	const float y = std::sin(phi) * sr;
	const float z = std::sqrt(std::max(0.0f, 1.0f - r2));

	const glsl::vec3 up = (std::abs(n.x) > 0.1f)
		? glsl::vec3(0.0f, 1.0f, 0.0f)
		: glsl::vec3(1.0f, 0.0f, 0.0f);
	const glsl::vec3 tangent   = glsl::normalize(glsl::cross(up, n));
	const glsl::vec3 bitangent = glsl::cross(n, tangent);

	return glsl::normalize(tangent * x + bitangent * y + n * z);
}

// Offset the origin along the surface normal, towards the side the new ray
// goes to. Much safer than pushing along the ray direction, which at grazing
// angles barely leaves the surface and at 0.2 units leaks through thin walls.
glsl::vec4 offsetRayOrigin(
	const glsl::vec4& position,
	const glsl::vec3& normal,
	const glsl::vec3& newDirection,
	float eps)
{
	const float side = (glsl::dot(normal, newDirection) >= 0.0f) ? 1.0f : -1.0f;
	return glsl::vec4(glsl::vec3(position) + normal * (side * eps), 1.0f);
}

inline bool isBad(const glsl::vec4& v)
{
	return !std::isfinite(v.x) || !std::isfinite(v.y) || !std::isfinite(v.z);
}

}

glsl::vec4 traceRay(
	const Ray& ray,
	World* p_world,
	PathState path)
{
	// Distance the new ray origin is pushed off the surface along the normal.
	// Tune to your scene scale.
	constexpr float RAY_EPSILON = 5e-2f;
	const glsl::vec4 MAGENTA(1.0f, 0.0f, 1.0f, 1.0f);

	Ray currentRay = ray;
	glsl::vec4 radiance(0.f);

	for (int bounce = 0; bounce < p_world->max_depth; ++bounce)
	{
		Hit hit;

		const bool hit_shape = p_world->bvh.intersectTLAS(currentRay, hit);
		const bool hit_plane = intersectPlanes(currentRay, hit, p_world->planes);
		const bool hit_any   = hit_shape || hit_plane;

		if (bounce == 0)
			radiance += visibleLightGlare(currentRay, hit_any, hit, p_world);

		if (!hit_any)
		{
			// Ray escaped: simple sky gradient (white horizon -> light blue zenith)
			const glsl::vec3 unit_direction =
				glsl::normalize(glsl::vec3(currentRay.direction));
			const float t = 0.5f * (unit_direction.y + 1.0f);

			glsl::vec4 skyColor = glsl::vec4(1.0f) * (1.0f - t);
			skyColor += glsl::vec4(0.25f, 0.37f, 0.5f, 1.0f) * t;

			radiance += path.throughput * skyColor;
			break;
		}

		Material* material = nullptr;
		if (hit.shape)
			material = p_world->materials[hit.shape->materialIndices[hit.triIdx]];
		else if (hit.plane)
			material = p_world->materials[hit.plane->materialIdx];

		if (!material)
			return MAGENTA; // missing material: make it obvious

		glsl::vec4 albedo = material->albedo;
		if (material->albedoMap)
			albedo = material->albedoMap->sampleF(hit.uv);

		const glsl::vec3 incident =
			glsl::normalize(glsl::vec3(currentRay.direction));
		const glsl::vec3 geomNormal =
			glsl::normalize(glsl::vec3(hit.normal));
		// Normal facing against the incoming ray (for opaque materials).
		const glsl::vec3 faceNormal =
			(glsl::dot(geomNormal, incident) > 0.0f) ? -geomNormal : geomNormal;

		// Direct lighting is not used by emissive / mirror materials: skip it.
		DirectLightResult directLight;
		const bool needsDirect =
			material->materialType != EMISSIVE &&
			material->materialType != MIRROR;
		if (needsDirect)
		{
			const glsl::vec3 viewDir = -incident;
			directLight = calculateDirectLighting(hit, viewDir, p_world, material);
		}

		bool terminate = false;
		glsl::vec3 newDirection;
		glsl::vec3 originNormal = faceNormal;

		switch (material->materialType)
		{
		case EMISSIVE:
		{
			radiance += path.throughput * albedo * material->emissionIntensity;
			terminate = true;
			break;
		}
		case DIFFUSE:
		{
			radiance += path.throughput * albedo *
				p_world->ambientColor * p_world->ambientStrength;
			radiance += path.throughput * albedo * directLight.diffuse;

			newDirection = cosineSampleHemisphere(faceNormal, path.seed);

			// BRDF = albedo/pi, pdf = cos/pi  ->  throughput *= albedo
			path.throughput *= albedo;
			break;
		}
		case MIRROR:
		{
			newDirection = glsl::normalize(reflect(incident, faceNormal));
			path.throughput *= albedo;
			break;
		}
		case METAL:
		{
			radiance += path.throughput * albedo * directLight.specular;

			const glsl::vec3 reflected = reflect(incident, faceNormal);

			float roughness = material->roughness;
			if (material->roughnessMap)
				roughness = material->roughnessMap->sampleF(hit.uv).x;

			const glsl::vec3 scatter = randomInUnitSphere(path.seed) * roughness;
			newDirection = glsl::normalize(reflected + scatter);

			// Scattered direction went under the surface: mirror it back up
			// instead of losing the energy.
			if (glsl::dot(newDirection, faceNormal) <= 0.0f)
				newDirection = reflect(newDirection, faceNormal);

			path.throughput *= albedo;
			break;
		}
		case GLASS:
		{
			radiance += path.throughput * directLight.specular;

			float currentIOR = material->indexOfRefraction;
			if (material->indexOfRefractionMap)
				currentIOR = material->indexOfRefractionMap->sampleF(hit.uv).x;

			glsl::vec3 outward_normal;
			float refraction_ratio;
			float cos_theta = glsl::dot(-incident, geomNormal);

			if (cos_theta > 0.0f)
			{
				// entering
				refraction_ratio = 1.0f / currentIOR;
				outward_normal = geomNormal;
			}
			else
			{
				// leaving
				refraction_ratio = currentIOR;
				outward_normal = -geomNormal;
				cos_theta = -cos_theta;
			}

			const float safe_cos = std::min(cos_theta, 1.0f);
			const float sin_theta = std::sqrt(std::max(0.0f, 1.0f - safe_cos * safe_cos));
			const bool cannot_refract = (refraction_ratio * sin_theta > 1.0f);

			if (cannot_refract ||
				schlick_fresnel(safe_cos, currentIOR) > randomFloat(path.seed))
				newDirection = reflect(incident, outward_normal);
			else
				newDirection = refract(incident, outward_normal, refraction_ratio);

			newDirection = glsl::normalize(newDirection);
			originNormal = geomNormal; // side is chosen by the new direction

			path.throughput *= albedo;
			break;
		}
		default:
			return MAGENTA; // unknown material type
		}

		if (terminate)
			break;

		currentRay.origin = offsetRayOrigin(
			hit.position, originNormal, newDirection, RAY_EPSILON);
		currentRay.direction = glsl::vec4(newDirection, 0.0f);

		// --- Russian roulette (unbiased) ---
		// Only after p_world->rr bounces: early bounces matter too much.
		if (bounce >= p_world->rr)
		{
			const float maxComp = std::max({
				path.throughput.x, path.throughput.y, path.throughput.z});
			const float survivalProbability = std::min(maxComp, 0.95f);

			if (survivalProbability < 0.01f)
				break; // too dark to matter

			if (randomFloat(path.seed) > survivalProbability)
				break;

			// Compensate for the paths we killed.
			path.throughput /= survivalProbability;
		}
	}

	// --- NaN / Inf detector: bright magenta makes bad samples obvious ---
	if (isBad(radiance))
		return MAGENTA;

	radiance.w = 1;
	return radiance;
}