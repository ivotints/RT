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
	PathState path)
{
	constexpr float RAY_EPSILON = 1e-1f;
	Ray currentRay = ray;
	glsl::vec4 radiance(0.f);

	for (int bounce = 0; bounce < p_world->max_depth; ++bounce)
	{
		Hit hit;

		bool hit_shape = p_world->bvh.intersectTLAS(currentRay, hit);
		bool hit_plane = intersectPlanes(currentRay, hit, p_world->planes);

		Material* material = nullptr;

		if ( !hit_shape && !hit_plane )
        {
            // ЛУЧ УЛЕТЕЛ В НЕБО
            // Создаем простой градиент или сплошной цвет неба
            glsl::vec3 unit_direction = glsl::normalize(glsl::vec3(currentRay.direction));
            
            // t будет от 0.0 до 1.0 в зависимости от высоты (Y)
            float t = 0.5f * (unit_direction.y + 1.0f); 
            
            // Смешиваем белый цвет (горизонт) и светло-синий (зенит)
            glsl::vec4 skyColor = glsl::vec4(1.0f) * (1.0f - t);
			skyColor += glsl::vec4(0.25f, 0.37f, 0.5f, 1.0f) * t;
            
            // Умножаем на throughput, чтобы металл окрасил небо в цвет золота!
            radiance += path.throughput * skyColor;
            
            break; 
        } else {
			if (hit.shape)
				material = p_world->materials[hit.shape->materialIndices[hit.triIdx]];
			else if (hit.plane)
				material = p_world->materials[hit.plane->materialIdx];
		}

		// if (hit.shape && hit.shape->ho == HIT_LIGHT)
		// {
		// 	glsl::vec3 outgoingDirection =
		// 		-glsl::vec3(currentRay.direction);

		// 	float cosTheta = glsl::dot(
		// 		glsl::vec3(hit.normal),
		// 		outgoingDirection
		// 	);

		// 	// Попали в тыльную сторону излучателя
		// 	if (cosTheta <= 0.0f)
		// 		break;

		// 	if (bounce == 0)
		// 	{
		// 		// Источник виден камерой только с лицевой стороны
		// 		radiance +=
		// 			material->visibleEmission *
		// 			material->emissionIntensity;
		// 	}
		// 	else
		// 	{
		// 		float emissionFalloff = std::pow(
		// 			cosTheta,
		// 			material->emissionExponent
		// 		);

		// 		radiance +=
		// 			path.throughput *
		// 			material->lightingEmission *
		// 			material->emissionIntensity *
		// 			emissionFalloff;
		// 	}

		// 	break;
		// }

		glsl::vec4 albedo;

		// if (hit.plane) {
		// 	albedo *= planeHorizonFade(-currentRay.direction, hit.normal);
		// }

		DirectLightResult directLight;
		// if (material->materialType != EMISSIVE)
		// {
			albedo = material->albedo;
			if (material->albedoMap)
				albedo = material->albedoMap->sampleF(hit.uv);
			glsl::vec3 viewDir = glsl::normalize(-glsl::vec3(currentRay.direction));
			directLight = calculateDirectLighting(hit, viewDir, p_world, material);
		// } else {
		// 	albedo = material->lightingEmission;
		// 	// albedo = material->albedo;
		// }
		
		switch (material->materialType)
		{
		case EMISSIVE:
		{
			radiance += path.throughput * albedo * material->emissionIntensity;
    		bounce = p_world->max_depth;
    		break;
		}
		case DIFFUSE:
        {
			// Матовый объект получает Ambient
            // radiance += path.throughput * albedo * p_world->ambientColor * p_world->ambientStrength;
            
            // Матовый объект получает диффузный свет.
            // (Некоторые матовые объекты, как пластик, тоже имеют блик - можно добавить и specular)
            radiance += path.throughput * albedo * directLight.diffuse;

            // 1. Получаем два случайных числа в диапазоне [0, 1).
            // Замените randomFloat() на вашу функцию генерации случайных чисел 
            // (желательно использовать seed из структуры path)
            float r1 = randomFloat(path.seed); 
            float r2 = randomFloat(path.seed); 

            // 2. Генерируем локальное направление (сэмплинг по косинусу)
            float z = std::sqrt(1.0f - r2);
            float phi = 2.0f * M_PIf * r1;
            float x = std::cos(phi) * std::sqrt(r2);
            float y = std::sin(phi) * std::sqrt(r2);

            // 3. Строим ортонормированный базис (TBN) вокруг нормали
            glsl::vec3 normal = glsl::normalize(glsl::vec3(hit.normal));

            // Выбираем вектор "вверх", который не коллинеарен нормали
            glsl::vec3 up = (std::abs(normal.x) > 0.1f) 
                ? glsl::vec3(0.0f, 1.0f, 0.0f) 
                : glsl::vec3(1.0f, 0.0f, 0.0f);

            glsl::vec3 tangent = glsl::normalize(glsl::cross(up, normal));
            glsl::vec3 bitangent = glsl::cross(normal, tangent);

            // 4. Переводим локальный вектор направления в мировые координаты
            glsl::vec3 newDirection = glsl::normalize(
                tangent * x + bitangent * y + normal * z
            );

            // 5. Задаем начало и направление для следующего отскока луча
            // Сдвигаем точку старта прямо по направлению нового полета
            currentRay.origin = glsl::vec4(glsl::vec3(hit.position) + newDirection * (RAY_EPSILON * 2.0f), 1.0f); 
            currentRay.direction = glsl::vec4(newDirection, 0.0f);

            // 6. Обновляем пропускную способность (throughput) пути
            // Уравнение: BRDF = albedo / PI, PDF = cos(theta) / PI.
            // При вычислении: (L_i * BRDF * cos(theta)) / PDF -> PI и cos(theta) сокращаются.
            // Остается только умножить текущий throughput на albedo.
            path.throughput *= albedo;
            break;
        }
		case MIRROR:
        {
            glsl::vec3 incident = glsl::normalize(glsl::vec3(currentRay.direction));
            glsl::vec3 normal = glsl::normalize(glsl::vec3(hit.normal));

            // Идеальное отражение
            glsl::vec3 reflected = reflect(incident, normal);

            // ИДЕАЛЬНЫЙ ОТСТУП
            currentRay.origin = glsl::vec4(glsl::vec3(hit.position) + reflected * (RAY_EPSILON * 2.0f), 1.0f);
            currentRay.direction = glsl::vec4(reflected, 0.0f);

            path.throughput *= albedo; 
            break;
        }
        case METAL:
        {
			radiance += path.throughput * albedo * directLight.specular;

            glsl::vec3 incident = glsl::normalize(glsl::vec3(currentRay.direction));
            glsl::vec3 normal = glsl::normalize(glsl::vec3(hit.normal));

            glsl::vec3 reflected = reflect(incident, normal);

            float currentRoughness = material->roughness;
            if (material->roughnessMap) {
                currentRoughness = material->roughnessMap->sampleF(hit.uv).x; 
            }

            glsl::vec3 scatter = randomInUnitSphere(path.seed) * currentRoughness;
            glsl::vec3 newDirection = glsl::normalize(reflected + scatter);

            // Хак сохранения энергии, который мы обсуждали (чтобы края не темнели)
            if (glsl::dot(newDirection, normal) <= 0.0f) {
                newDirection = reflect(newDirection, normal);
            }

            // ИДЕАЛЬНЫЙ ОТСТУП ПО ВЕКТОРУ
            // Теперь мы точно знаем, что луч смотрит наружу, и безопасно сдвигаем его
            currentRay.origin = glsl::vec4(glsl::vec3(hit.position) + newDirection * (RAY_EPSILON * 2.0f), 1.0f);
            currentRay.direction = glsl::vec4(newDirection, 0.0f);

            path.throughput *= albedo;
            break;
        }
		case GLASS:
        {
            radiance += path.throughput * directLight.specular;

            glsl::vec3 incident = glsl::normalize(glsl::vec3(currentRay.direction));
            glsl::vec3 normal = glsl::normalize(glsl::vec3(hit.normal));

            // Получаем IOR
            float currentIOR = material->indexOfRefraction;
            if (material->indexOfRefractionMap) {
                currentIOR = material->indexOfRefractionMap->sampleF(hit.uv).x;
            }

            glsl::vec3 outward_normal;
            float refraction_ratio;
            float cos_theta = glsl::dot(-incident, normal);

            if (cos_theta > 0.0f) {
                refraction_ratio = 1.0f / currentIOR;
                outward_normal = normal;
            } else {
                refraction_ratio = currentIOR;
                outward_normal = -normal;
                cos_theta = -cos_theta;
            }

            // Защита косинуса от погрешностей float
            float safe_cos = std::min(cos_theta, 1.0f);
            
            // Математически безопасная проверка TIR
            float sin_theta = std::sqrt(std::max(0.0f, 1.0f - safe_cos * safe_cos));
            bool cannot_refract = (refraction_ratio * sin_theta > 1.0f);
            
            glsl::vec3 newDirection;

            if (cannot_refract || schlick_fresnel(safe_cos, currentIOR) > randomFloat(path.seed)) {
                newDirection = reflect(incident, outward_normal);
            } else {
                newDirection = refract(incident, outward_normal, refraction_ratio);
            }

            // ТОТ САМЫЙ ОТСТУП, КОТОРЫЙ СПАСАЕТ СИЛУЭТЫ
            currentRay.origin = glsl::vec4(glsl::vec3(hit.position) + newDirection * (RAY_EPSILON * 2.0f), 1.0f);
            currentRay.direction = glsl::vec4(newDirection, 0.0f);

            path.throughput *= albedo;
            break;
        }
		default:
			path.throughput = glsl::vec4(0.0f);
            return glsl::vec4(1.0f, 0.0f, 1.0f, 1.0f); // R=1, G=0, B=1
			// return radiance;
		}

		// --- РУССКАЯ РУЛЕТКА ---
		// Начинаем применять только после n-го отскока. 
		// Первые отскоки слишком важны для качества картинки, их убивать нельзя.
		if (bounce >= p_world->rr) 
		{
			// 1. Считаем вероятность выживания луча (от 0.0 до 1.0)
			// Берем самый яркий канал цвета. Чем ярче луч, тем выше шанс выжить.
			float survivalProbability = std::max({path.throughput.x, path.throughput.y, path.throughput.z});
			
			// Ограничиваем максимальную вероятность 95%, чтобы избежать бесконечных циклов
			// в идеально белых или зеркальных комнатах
			survivalProbability = std::min(survivalProbability, 0.95f);

			// Защита от нулевой вероятности
			if (survivalProbability < 0.01f) {
				break; // Луч слишком темный, убиваем без сожалений
			}

			// 2. Вращаем барабан!
			if (randomFloat(path.seed) > survivalProbability) 
			{
				break; // БАМ! Луч убит, выходим из цикла, процессор свободен.
			}

			// 3. МАТЕМАТИЧЕСКАЯ МАГИЯ (Unbiased)
			// Если луч выжил, мы обязаны искусственно сделать его ярче!
			// Это компенсирует потерю энергии от тех лучей, которые мы только что убили,
			// чтобы общая яркость сцены осталась физически правильной.
			path.throughput /= survivalProbability;
		}

	}

	// --- ДЕТЕКТОР ОШИБОК (NaN / Infinity) ---
    // Если где-то в цикле произошло деление на 0 или корень из отрицательного числа
    if (std::isnan(radiance.x) || std::isnan(radiance.y) || std::isnan(radiance.z) ||
        std::isinf(radiance.x) || std::isinf(radiance.y) || std::isinf(radiance.z)) 
    {
        // Возвращаем ЯРКО-РОЗОВЫЙ цвет (Маджента), чтобы сразу увидеть ошибку
        return glsl::vec4(1.0f, 0.0f, 1.0f, 1.0f); 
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
