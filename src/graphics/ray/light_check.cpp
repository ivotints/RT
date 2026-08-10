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
            glsl::dot(
                glsl::vec3(hit.normal),
                L
            ),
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
