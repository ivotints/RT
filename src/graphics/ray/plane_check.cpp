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
	hit.u -= std::truncf (hit.u);
	hit.u = hit.u < 0 ? hit.u + 1 : hit.u;

	hit.v = jLength2 > 1e-5f	// FLT_EPSILON
		? glsl::dot(local, plane->basis.j) / jLength2
		: 0.f;
	hit.v -= std::truncf (hit.v);
	hit.v = hit.v < 0 ? hit.v + 1 : hit.v;
	
	hit.uv = glsl::vec2 (hit.u, hit.v);

	hit.triIdx = SIZE_MAX;
    return true;
}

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
    float jLength2 = radius2; //glsl::dot(plane->basis.j, plane->basis.j);
    float kLength2 = radius2; //glsl::dot(plane->basis.k, plane->basis.k);

    if (iLength2 > 1e-5f && jLength2 > 1e-5f && kLength2 > 1e-5f) {
        // Проецируем точку на локальные оси для получения нормализованных координат
		plane->basis.j = glsl::normalize(plane->basis.j) * glsl::length(plane->basis.i);
		plane->basis.k = glsl::normalize(plane->basis.k) * glsl::length(plane->basis.i);
        float x = glsl::dot(localPos, plane->basis.i) / iLength2;
        float y = glsl::dot(localPos, plane->basis.j) / jLength2;
        float z = glsl::dot(localPos, plane->basis.k) / kLength2;
        
        // u от 0 до 1 (по экватору), v от 0 до 1 (от полюса к полюсу)
        hit.u = 0.5f + std::atan2(z, x) / (2.0f * M_PIf);
        hit.v = 0.5f - std::asin(std::fmax(-1.0f, std::fmin(1.0f, y))) / M_PIf;

		hit.uv = glsl::vec2 (hit.u, hit.v);
    } else {
        hit.u = 0.f;
        hit.v = 0.f;
    }

    hit.triIdx = SIZE_MAX;
    return true;
}

bool intersectCylinderPlane(
    const Ray& ray,
    Plane* plane,
    Hit& hit)
{
    glsl::vec3 rayOrigin = glsl::vec3(ray.origin);
    glsl::vec3 rayDir = glsl::vec3(ray.direction);
    glsl::vec3 center = plane->basis.coord;

    // Вектор оси цилиндра и половина высоты (из basis.j)
    glsl::vec3 axisJ = plane->basis.j;
    float h2 = glsl::dot(axisJ, axisJ);
    if (h2 < 1e-7f) return false; // Защита от нулевого вектора высоты
    
    float h = std::sqrt(h2);
    glsl::vec3 axis = axisJ / h; // Нормализованная ось цилиндра

    // Радиус (из basis.i)
    float radius2 = glsl::dot(plane->basis.i, plane->basis.i);
    if (radius2 < 1e-7f) return false; // Защита от нулевого радиуса
    float radius = std::sqrt(radius2);

    glsl::vec3 oc = rayOrigin - center;

    // Проекции направления луча и вектора oc на ось цилиндра
    float dirDotAxis = glsl::dot(rayDir, axis);
    float ocDotAxis = glsl::dot(oc, axis);

    // Векторы, ортогональные оси цилиндра (для пересечения с "бесконечной" трубой)
    glsl::vec3 u = rayDir - axis * dirDotAxis;
    glsl::vec3 w = oc - axis * ocDotAxis;

    // Коэффициенты квадратного уравнения для боковой поверхности
    float a = glsl::dot(u, u);
    float b = 2.0f * glsl::dot(u, w);
    float c = glsl::dot(w, w) - radius2;

    float discriminant = b * b - 4.0f * a * c;

    float t_closest = hit.t;
    bool hasHit = false;
    int hitType = 0;   // 1 - труба, 2 - верхняя крышка, 3 - нижняя крышка
    float hitY = 0.0f; // Локальная высота точки пересечения на оси [-h, h]

    // 1. Проверка пересечения с боковой поверхностью (трубой)
    if (discriminant >= 0.0f && a > 1e-7f) {
        float sqrtD = std::sqrt(discriminant);
        float t0 = (-b - sqrtD) / (2.0f * a);
        float t1 = (-b + sqrtD) / (2.0f * a);

        // Проверяем оба корня
        for (float t : {t0, t1}) {
            if (t > EPS_GEOM && t < t_closest) {
                // Проекция точки пересечения на ось должна быть в пределах [-h, h]
                float y = ocDotAxis + t * dirDotAxis;
                if (std::abs(y) <= h) {
                    t_closest = t;
                    hasHit = true;
                    hitType = 1;
                    hitY = y;
                }
            }
        }
    }

    // 2. Проверка пересечения с крышками цилиндра
    if (std::abs(dirDotAxis) > 1e-7f) {
        // Верхняя крышка (+h)
        float tTop = (h - ocDotAxis) / dirDotAxis;
        if (tTop > EPS_GEOM && tTop < t_closest) {
            glsl::vec3 pTopLocal = oc + rayDir * tTop; // Локальная позиция относительно центра
            glsl::vec3 pTopOrth = pTopLocal - axis * h; // Отброс проекции оси для получения радиус-вектора на крышке
            if (glsl::dot(pTopOrth, pTopOrth) <= radius2) {
                t_closest = tTop;
                hasHit = true;
                hitType = 2;
                hitY = h;
            }
        }

        // Нижняя крышка (-h)
        float tBot = (-h - ocDotAxis) / dirDotAxis;
        if (tBot > EPS_GEOM && tBot < t_closest) {
            glsl::vec3 pBotLocal = oc + rayDir * tBot;
            glsl::vec3 pBotOrth = pBotLocal - axis * (-h);
            if (glsl::dot(pBotOrth, pBotOrth) <= radius2) {
                t_closest = tBot;
                hasHit = true;
                hitType = 3;
                hitY = -h;
            }
        }
    }

    // Если луч прошел мимо
    if (!hasHit)
        return false;

    // Обновляем данные о пересечении
    hit.t = t_closest;
    hit.position = ray.origin + ray.direction * t_closest;
    hit.ishited = true;
    hit.shape = nullptr;
    hit.plane = plane;

    glsl::vec3 localPos = glsl::vec3(hit.position) - center;

    // Расчет нормали
    if (hitType == 1) {
        // Для боковой поверхности: вектор от оси цилиндра к точке, нормализованный
        glsl::vec3 normalLocal = localPos - axis * hitY;
        hit.normal = glsl::vec4(normalLocal / radius, 0.0f);
    } else if (hitType == 2) {
        // Нормаль верхней крышки совпадает с направлением оси
        hit.normal = glsl::vec4(axis, 0.0f);
    } else if (hitType == 3) {
        // Нормаль нижней крышки противоположна направлению оси
        hit.normal = glsl::vec4(-axis, 0.0f);
    }

    // Вычисление UV-координат (цилиндрический маппинг)
    float iLength2 = radius2;
    float kLength2 = radius2; //glsl::dot(plane->basis.k, plane->basis.k);

    if (iLength2 > 1e-5f && kLength2 > 1e-5f) {
		plane->basis.k = glsl::normalize(plane->basis.k) * glsl::length(plane->basis.i);
        float x = glsl::dot(localPos, plane->basis.i) / iLength2;
        float z = glsl::dot(localPos, plane->basis.k) / kLength2;
        
        if (hitType == 1) {
            // Маппинг боковой поверхности: u вокруг цилиндра, v по высоте
            hit.u = 0.5f + std::atan2(z, x) / (2.0f * M_PIf);
            hit.v = (hitY + h) / (2.0f * h); // Нормализация от 0 (низ) до 1 (верх)
        } else {
            // Плоский маппинг на крышках (u, v центрированы на 0.5, в пределах радиуса)
            hit.u = x * 0.5f + 0.5f;
            hit.v = z * 0.5f + 0.5f;
        }
		hit.uv = glsl::vec2 (hit.u, hit.v);
    } else {
        hit.u = 0.f;
        hit.v = 0.f;
    }

    hit.triIdx = SIZE_MAX;
    return true;
}

bool intersectConePlane(
    const Ray& ray,
    Plane* plane,
    Hit& hit)
{
    glsl::vec3 rayOrigin = glsl::vec3(ray.origin);
    glsl::vec3 rayDir = glsl::vec3(ray.direction);
    glsl::vec3 center = plane->basis.coord;

    // Вектор оси конуса и половина высоты (из basis.j)
    glsl::vec3 axisJ = plane->basis.j;
    float h2 = glsl::dot(axisJ, axisJ);
    if (h2 < 1e-7f) return false;
    
    float h = std::sqrt(h2);
    glsl::vec3 axis = axisJ / h; // Нормализованная ось конуса, указывает на вершину (apex)

    // Радиус основания (из basis.i)
    float radius2 = glsl::dot(plane->basis.i, plane->basis.i);
    if (radius2 < 1e-7f) return false;
    float R = std::sqrt(radius2);

    glsl::vec3 oc = rayOrigin - center;

    // Проекции направления луча и вектора oc на ось конуса
    float d_y = glsl::dot(rayDir, axis);
    float y_0 = glsl::dot(oc, axis);

    // Векторы, ортогональные оси конуса
    glsl::vec3 u = rayDir - axis * d_y;
    glsl::vec3 w = oc - axis * y_0;

    // Параметры конуса: радиус меняется от R при y = -h до 0 при y = h
    float k = R / (2.0f * h); // Отношение радиуса к полной высоте (тангенс угла)
    
    // Функция изменения радиуса вдоль луча: rho(t) = rho_0 + t * rho_d
    float rho_0 = k * (h - y_0);
    float rho_d = -k * d_y;

    // Коэффициенты квадратного уравнения для боковой поверхности
    float a = glsl::dot(u, u) - rho_d * rho_d;
    float b = 2.0f * (glsl::dot(u, w) - rho_0 * rho_d);
    float c = glsl::dot(w, w) - rho_0 * rho_0;

    float discriminant = b * b - 4.0f * a * c;

    float t_closest = hit.t;
    bool hasHit = false;
    int hitType = 0;   // 1 - боковая поверхность, 2 - основание
    float hitY = 0.0f; // Локальная высота точки пересечения на оси [-h, h]

    // 1. Проверка пересечения с боковой поверхностью
    if (std::abs(a) > 1e-7f) {
        if (discriminant >= 0.0f) {
            float sqrtD = std::sqrt(discriminant);
            float t0 = (-b - sqrtD) / (2.0f * a);
            float t1 = (-b + sqrtD) / (2.0f * a);

            for (float t : {t0, t1}) {
                if (t > EPS_GEOM && t < t_closest) {
                    float y = y_0 + t * d_y;
                    if (y >= -h && y <= h) { // Точка не должна выходить за пределы высоты
                        t_closest = t;
                        hasHit = true;
                        hitType = 1;
                        hitY = y;
                    }
                }
            }
        }
    } else if (std::abs(b) > 1e-7f) {
        // Краевой случай: луч параллелен образующей конуса (a == 0, уравнение линейное)
        float t = -c / b;
        if (t > EPS_GEOM && t < t_closest) {
            float y = y_0 + t * d_y;
            if (y >= -h && y <= h) {
                t_closest = t;
                hasHit = true;
                hitType = 1;
                hitY = y;
            }
        }
    }

    // 2. Проверка пересечения с основанием конуса (крышка при y = -h)
    if (std::abs(d_y) > 1e-7f) {
        float tBot = (-h - y_0) / d_y;
        if (tBot > EPS_GEOM && tBot < t_closest) {
            glsl::vec3 pBotLocal = oc + rayDir * tBot;
            glsl::vec3 pBotOrth = pBotLocal - axis * (-h);
            if (glsl::dot(pBotOrth, pBotOrth) <= radius2) { // Точка внутри круга основания
                t_closest = tBot;
                hasHit = true;
                hitType = 2;
                hitY = -h;
            }
        }
    }

    // Если луч прошел мимо
    if (!hasHit)
        return false;

    // Обновляем данные о пересечении
    hit.t = t_closest;
    hit.position = ray.origin + ray.direction * t_closest;
    hit.ishited = true;
    hit.shape = nullptr;
    hit.plane = plane;

    glsl::vec3 localPos = glsl::vec3(hit.position) - center;

    // Расчет нормали
    if (hitType == 1) {
        // Вектор от оси конуса к точке на поверхности
        glsl::vec3 p_orth = localPos - axis * hitY;
        float current_r = k * (h - hitY);
        
        // Математический градиент конуса: радиальная + корректирующая осевая составляющая
        glsl::vec3 normalLocal = p_orth + axis * (k * current_r);
        float len = glsl::length(normalLocal);
        
        if (len > 1e-7f) {
            hit.normal = glsl::vec4(normalLocal / len, 0.0f);
        } else {
            // Fallback для точного попадания в самое острие (apex)
            hit.normal = glsl::vec4(axis, 0.0f); 
        }
    } else if (hitType == 2) {
        // Нормаль основания направлена строго вниз от вершины
        hit.normal = glsl::vec4(-axis, 0.0f);
    }

    // Вычисление UV-координат
    float iLength2 = radius2;
    float kLength2 = radius2; //glsl::dot(plane->basis.k, plane->basis.k);

    if (iLength2 > 1e-5f && kLength2 > 1e-5f) {
		plane->basis.k = glsl::normalize(plane->basis.k) * glsl::length(plane->basis.i);
        float x = glsl::dot(localPos, plane->basis.i) / iLength2;
        float z = glsl::dot(localPos, plane->basis.k) / kLength2;
        
        if (hitType == 1) {
            // Маппинг боковой поверхности: u вокруг конуса, v по высоте
            hit.u = 0.5f + std::atan2(z, x) / (2.0f * M_PIf);
            hit.v = (hitY + h) / (2.0f * h); // Нормализация от 0 (низ) до 1 (верх)
        } else {
            // Плоский маппинг на основании (u, v центрированы на 0.5, в пределах радиуса)
            hit.u = x * 0.5f + 0.5f;
            hit.v = z * 0.5f + 0.5f;
        }
		hit.uv = glsl::vec2 (hit.u, hit.v);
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
			case ObjectType::CYLINDER_PLANE:
				if (intersectCylinderPlane(ray, plane, hit))
					intersected = true;
				break;
			case ObjectType::CONE_PLANE:
				if (intersectConePlane(ray, plane, hit))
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
