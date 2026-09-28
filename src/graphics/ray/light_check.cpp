#include <vector>
#include <algorithm>
#include "ray.hpp"
#include "world.hpp"
#include "shape.hpp"

DirectLightResult calculateDirectLighting(
    Hit& hit,
    const glsl::vec3& viewDir,
    World* p_world,
    Material* material
) {
    DirectLightResult result;

    for (const Light* light : p_world->lights)
    {
		glsl::vec3 toLight;
		float lightDistance = MAXFLOAT - FLT_EPSILON;
		glsl::vec3 L;

		switch(light->type) {
			case ObjectType::DIRECT:
				toLight = glsl::vec3(light->basis.coord - hit.position);
				lightDistance = glsl::length(toLight);
				L = glsl::normalize(toLight);
				break;
			case ObjectType::PARALLEL:
				L = -light->basis.forward;
				break;
			default:
				break;
		}

        float NdotL = std::max(glsl::dot(glsl::vec3(hit.normal), L), 0.f);

        if (NdotL > FLT_EPSILON)
		// if (NdotL > 1e-5f)
        {
            constexpr float SHADOW_EPSILON = 1e-2f; 

            // Наш уровень прозрачности (1.0 = свет проходит полностью)
            glsl::vec4 shadowTransparency(1.0f);
            
            Ray currentShadowRay(hit.position + hit.normal * SHADOW_EPSILON, glsl::vec4(L, 0.f));
			currentShadowRay.isShadowRay = true;
            float remainingDistance = lightDistance;

            // 1. ЛОГИКА ТЕНЕЙ (Пробиваем стекло)
            for (int step = 0; step < 4; ++step)
            {
                Hit shadowHit;
                shadowHit.t = FLT_MAX;
                shadowHit.ishited = false;

                bool hit_shape = p_world->bvh.intersectTLAS(currentShadowRay, shadowHit);
                bool hit_plane = intersectPlanes(currentShadowRay, shadowHit, p_world->planes);

                if ((hit_shape || hit_plane) && shadowHit.t < remainingDistance - SHADOW_EPSILON)
                {
                    Material* shadowMaterial = nullptr;
                    if (shadowHit.shape)
                        shadowMaterial = p_world->materials[shadowHit.shape->materialIndices[shadowHit.triIdx]];
                    else if (shadowHit.plane)
                        shadowMaterial = p_world->materials[shadowHit.plane->materialIdx];

                    if (shadowMaterial) {
						switch (shadowMaterial->materialType) {
							case GLASS:
								// 1. Впитываем цвет. Убираем 0.7f, чтобы стекло давало сочный, а не серый цвет
								shadowTransparency *= shadowMaterial->albedo;
								// 2. Сдвигаем луч сквозь поверхность
								currentShadowRay.origin = glsl::vec4(
									glsl::vec3(currentShadowRay.origin) + L * (shadowHit.t + SHADOW_EPSILON), 
									1.0f
								);
								// 3. Честно пересчитываем дистанцию до света! 
								remainingDistance = glsl::length(glsl::vec3(light->basis.coord) - glsl::vec3(currentShadowRay.origin));
								break;
							case EMISSIVE:
								break;
							default:
								shadowTransparency = glsl::vec4(0.0f); // Глухая тень
								step = 4;
						}
                	} else {
                    	break; // Препятствий нет, долетели до света
                	}
	            }
			}

			// Если свет прошел сквозь препятствия
            if (glsl::dot(glsl::vec3(shadowTransparency), glsl::vec3(1.0f)) > 0.001f)
            {
                // 2. ВАША ФОРМУЛА ЗАТУХАНИЯ СВЕТА (UE4 Falloff)
                float attenuation = 1.0f; // Для солнца затухания нет

                if (light->type == ObjectType::DIRECT) 
                {
                    float distanceSq = lightDistance * lightDistance;
                    float radiusSq = light->influenceRadius * light->influenceRadius;

                    float num = std::max(1.0f - (distanceSq * distanceSq) / (radiusSq * radiusSq), 0.0f);
                    num = num * num;

                    float den = std::max(distanceSq, light->influenceRadius);
                    attenuation = num / den;
                }

                // 3. ПРИМЕНЯЕМ ПРОЗРАЧНОСТЬ К ЭНЕРГИИ СВЕТА
                glsl::vec4 lightEnergy = Color::Color2Colorf(light->color) * 
                                         light->ratio * 
                                         attenuation * 
                                         shadowTransparency; // <--- Магия здесь

                // СЧИТАЕМ МАТОВЫЙ СВЕТ (Diffuse)
                result.diffuse += lightEnergy * NdotL;

                // СЧИТАЕМ БЛИК (Specular)
                glsl::vec3 halfVector = glsl::normalize(L + viewDir);
                float NdotH = std::max(glsl::dot(glsl::vec3(hit.normal), halfVector), 0.0f);
                
                float shininess = std::max(std::pow(1.0f - material->roughness, 4.0f) * 1024.0f, 1.0f);
                float specPower = std::pow(NdotH, shininess);
                
                result.specular += lightEnergy * specPower;
            }
        }
    }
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
