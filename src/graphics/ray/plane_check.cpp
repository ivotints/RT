#include <vector>
#include "ray.hpp"
#include "material.hpp"
#include "sampling.hpp"
#include "world.hpp"
#include "shape.hpp"

bool intersectPlane(
    const Ray& ray,
    Plane* plane,
    Hit& hit)
{
    // constexpr float EPSILON = 1e-6f;

    // denominator = D · N
    float denominator =
        glsl::dot(
            glsl::vec3(ray.direction),
            glsl::vec3(plane->basis.k)
        );

	// float cosViewAngle = std::abs( denominator );

	// float horizonFactor =
	// 	glsl::smoothstep(
	// 		0.0f,
	// 		0.05f,
	// 		cosViewAngle
	// 	);

	// albedo *= horizonFactor;

    // Луч параллелен плоскости
    if (std::abs(denominator) < 1e-4f)
        return false;

    // t = ((P - O) · N) / (D · N)
    float t =
        glsl::dot(
            glsl::vec3(plane->basis.coord - ray.origin),
            glsl::vec3(plane->basis.k)
        ) / denominator;

    if (t <= EPS_GEOM || t >= hit.t)
		return false;

    hit.t = t;
    hit.position =
        ray.origin + ray.direction * t;

    hit.normal = glsl::vec4(plane->basis.k, 0.f);

    hit.ishited = true;
    hit.shape = nullptr;
	hit.plane = plane;

	glsl::vec3 local = glsl::vec3(hit.position) - plane->basis.coord;
	float iLength2 = glsl::dot(plane->basis.i, plane->basis.i);
	float jLength2 = glsl::dot(plane->basis.j, plane->basis.j);

	hit.u = iLength2 > 1e-5f	// FLT_EPSILON
		? glsl::dot(local, plane->basis.i) / iLength2
		: 0.f;

	hit.v = jLength2 > 1e-5f	// FLT_EPSILON
		? glsl::dot(local, plane->basis.j) / jLength2
		: 0.f;

	hit.triIdx = SIZE_MAX;
    return true;
}

// #include <cmath> // Для std::sqrt, std::atan2, std::asin

bool intersectSpherePlane(
    const Ray& ray,
    Plane* plane,
    Hit& hit)
{
    glsl::vec3 rayOrigin = glsl::vec3(ray.origin);
    glsl::vec3 rayDir = glsl::vec3(ray.direction);
    glsl::vec3 center = plane->basis.coord;

    // Вектор от центра сферы к началу луча
    glsl::vec3 oc = rayOrigin - center;

    // Квадрат радиуса сферы определяется длиной вектора basis.i
    float radius2 = glsl::dot(plane->basis.i, plane->basis.i);

    // Коэффициенты квадратного уравнения
    float a = glsl::dot(rayDir, rayDir);
    float b = 2.0f * glsl::dot(oc, rayDir);
    float c = glsl::dot(oc, oc) - radius2;

    float discriminant = b * b - 4.0f * a * c;

    // Если дискриминант меньше нуля, луч не пересекает сферу
    if (discriminant < 0.0f)
        return false;

    float sqrtD = std::sqrt(discriminant);

    // Находим два корня уравнения (ближняя и дальняя точки пересечения)
    float t0 = (-b - sqrtD) / (2.0f * a);
    float t1 = (-b + sqrtD) / (2.0f * a);

    // Выбираем наименьший положительный t (ближайшую точку)
    float t = t0;
    if (t <= EPS_GEOM) {
        t = t1;
        if (t <= EPS_GEOM)
            return false; // Сфера находится позади начала луча
    }

    // Проверяем, не перекрыто ли пересечение более близким объектом
    if (t >= hit.t)
        return false;

    // Обновляем данные о пересечении
    hit.t = t;
    hit.position = ray.origin + ray.direction * t;

    // Вычисляем локальную позицию точки пересечения относительно центра
    glsl::vec3 localPos = glsl::vec3(hit.position) - center;
    float radius = std::sqrt(radius2);
    
    // Нормаль для сферы — это нормализованный вектор от центра к точке поверхности
    hit.normal = glsl::vec4(localPos / radius, 0.f);

    hit.ishited = true;
    hit.shape = nullptr;
    hit.plane = plane; // Замените на нужное поле, например hit.node, если структура общая

    // Вычисление UV-координат (сферический маппинг) на основе локального базиса
    float iLength2 = radius2;
    float jLength2 = glsl::dot(plane->basis.j, plane->basis.j);
    float kLength2 = glsl::dot(plane->basis.k, plane->basis.k);

    if (iLength2 > 1e-5f && jLength2 > 1e-5f && kLength2 > 1e-5f) {
        // Проецируем точку на локальные оси для получения нормализованных координат
        float x = glsl::dot(localPos, plane->basis.i) / iLength2;
        float y = glsl::dot(localPos, plane->basis.j) / jLength2;
        float z = glsl::dot(localPos, plane->basis.k) / kLength2;

        constexpr float PI = 3.14159265359f;
        
        // u от 0 до 1 (по экватору), v от 0 до 1 (от полюса к полюсу)
        hit.u = 0.5f + std::atan2(z, x) / (2.0f * PI);
        hit.v = 0.5f - std::asin(std::fmax(-1.0f, std::fmin(1.0f, y))) / PI;
    } else {
        hit.u = 0.f;
        hit.v = 0.f;
    }

    hit.triIdx = SIZE_MAX;
    return true;
}

bool intersectPlanes(
    const Ray& ray,
    Hit& hit,
    const std::vector<Plane*>& planes)
{
    bool intersected = false;

    for (Plane* plane : planes)
    {
		switch (plane->type) {
			case ObjectType::PLANE:
				if (intersectPlane(ray, plane, hit))
					intersected = true;
				break;
			case ObjectType::SPHERE_PLANE:
				if (intersectSpherePlane(ray, plane, hit))
					intersected = true;
				break;
			case ObjectType::SPHERE_LIGHT:
				if (!ray.isShadowRay && intersectSpherePlane(ray, plane, hit))
					intersected = true;
				break;
			default:
				break;
		}
    }

    return intersected;
}

float smoothstep(float edge0, float edge1, float x)
{
    float t = std::clamp(
        (x - edge0) / (edge1 - edge0),
        0.f,
        1.f
    );

    return t * t * (3.f - 2.f * t);
}

float planeHorizonFade(
    const glsl::vec4& rayDirection,
    const glsl::vec4& planeNormal)
{
    constexpr float cosLimit = (M_PIf / 180.f) * 2.f; // зона затухания от горизонта, градусы

    float cosAngle = std::abs(
        glsl::dot(
            glsl::vec3(rayDirection),
            glsl::vec3(planeNormal)
        )
    );

	float t = std::clamp(
        cosAngle / cosLimit,
        0.f,
        1.f
    );

    return t * t * (3.f - 2.f * t);
}
