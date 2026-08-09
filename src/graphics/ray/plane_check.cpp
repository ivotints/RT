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
    if (std::abs(denominator) < FLT_EPSILON)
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

	hit.u = iLength2 > FLT_EPSILON
		? glsl::dot(local, plane->basis.i) / iLength2
		: 0.f;

	hit.v = jLength2 > FLT_EPSILON
		? glsl::dot(local, plane->basis.j) / jLength2
		: 0.f;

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
        if (intersectPlane(ray, plane, hit))
            intersected = true;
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
