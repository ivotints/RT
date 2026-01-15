#pragma once

#include <cassert> 
#include "aabb.hpp"
#include <iostream>

enum class FrustumResult { OUTSIDE, PARTIAL, INSIDE };

struct Frustum {
	enum class PlaneId : size_t {
		Left,
		Right,
		Bottom,
		Top,
		Near,
		Far
	};

	struct Plane {
		glsl::vec3 normal;
		float d;

		inline float distance(const glsl::vec3& point) const {
			return glsl::dot(normal, point) + d;
		}
	};

	Plane planes[6];

	inline Plane makePlane(const glsl::vec4& v) {
		Plane p;
		p.normal = glsl::vec3(v);
		p.d = v.w;

		float len = length(p.normal);
		p.normal = glsl::normalize(p.normal);
		p.d	  /= len;
		return p;
	}

	// inline void buildVPSpace(const glsl::mat4& VP) {
	// 	planes[(size_t)PlaneId::Left]   = makePlane(VP[3] + VP[0]);
	// 	planes[(size_t)PlaneId::Right]  = makePlane(VP[3] - VP[0]);
	// 	planes[(size_t)PlaneId::Bottom] = makePlane(VP[3] + VP[1]);
	// 	planes[(size_t)PlaneId::Top]	= makePlane(VP[3] - VP[1]);
	// 	planes[(size_t)PlaneId::Near]   = makePlane(VP[3] + VP[2]);
	// 	planes[(size_t)PlaneId::Far]	= makePlane(VP[3] - VP[2]);

	// 	std::cout << "PlaneId::Left: " << planes[(size_t)PlaneId::Left].normal << ", d=" << planes[(size_t)PlaneId::Left].d << std::endl;
	// 	std::cout << "PlaneId::Right: " << planes[(size_t)PlaneId::Right].normal << ", d=" << planes[(size_t)PlaneId::Right].d << std::endl;
	// 	std::cout << "PlaneId::Bottom: " << planes[(size_t)PlaneId::Bottom].normal << ", d=" << planes[(size_t)PlaneId::Bottom].d << std::endl;
	// 	std::cout << "PlaneId::Top: " << planes[(size_t)PlaneId::Top].normal << ", d=" << planes[(size_t)PlaneId::Top].d << std::endl;
	// 	std::cout << "PlaneId::Near: " << planes[(size_t)PlaneId::Near].normal << ", d=" << planes[(size_t)PlaneId::Near].d << std::endl;
	// 	std::cout << "PlaneId::Far: " << planes[(size_t)PlaneId::Far].normal << ", d=" << planes[(size_t)PlaneId::Far].d << std::endl;
	// }

	inline void buildViewSpace(float fovY, float aspect, float near, float far) {
		float tanY = std::tan(fovY * 0.5f);
		float tanX = tanY * aspect;

		planes[(size_t)PlaneId::Left]   = { glsl::normalize(glsl::vec3(1,  0, -tanX)), 0 };
		planes[(size_t)PlaneId::Right]  = { glsl::normalize(glsl::vec3(-1,  0, -tanX)), 0 };
		planes[(size_t)PlaneId::Bottom] = { glsl::normalize(glsl::vec3( 0,  1, -tanY)), 0 };
		planes[(size_t)PlaneId::Top]    = { glsl::normalize(glsl::vec3( 0, -1, -tanY)), 0 };
		planes[(size_t)PlaneId::Near] = { { 0, 0, -1 }, -near };
		planes[(size_t)PlaneId::Far]  = { { 0, 0,  1 },  far };

		std::cout << "PlaneId::Left: " << planes[(size_t)PlaneId::Left].normal << ", d=" << planes[(size_t)PlaneId::Left].d << std::endl;
		std::cout << "PlaneId::Right: " << planes[(size_t)PlaneId::Right].normal << ", d=" << planes[(size_t)PlaneId::Right].d << std::endl;
		std::cout << "PlaneId::Bottom: " << planes[(size_t)PlaneId::Bottom].normal << ", d=" << planes[(size_t)PlaneId::Bottom].d << std::endl;
		std::cout << "PlaneId::Top: " << planes[(size_t)PlaneId::Top].normal << ", d=" << planes[(size_t)PlaneId::Top].d << std::endl;
		std::cout << "PlaneId::Near: " << planes[(size_t)PlaneId::Near].normal << ", d=" << planes[(size_t)PlaneId::Near].d << std::endl;
		std::cout << "PlaneId::Far: " << planes[(size_t)PlaneId::Far].normal << ", d=" << planes[(size_t)PlaneId::Far].d << std::endl;
	}

	// -----------------------------
	// intersects(AABB)
	// -----------------------------
	FrustumResult intersects(const AABB& box) const {
		bool allInside = true;
		float pf,nf;

		for (size_t i = 0; i < 6; ++i) {
			const Plane& p = planes[i];

			// positive/negative vertex
			glsl::vec3 pVertex = box.min;
			glsl::vec3 nVertex = box.max;

			if (p.normal.x >= 0) {
				pVertex.x = box.max.x;
				nVertex.x = box.min.x;
			}
			if (p.normal.y >= 0) {
				pVertex.y = box.max.y;
				nVertex.y = box.min.y;
			}
			if (p.normal.z >= 0) {
				pVertex.z = box.max.z;
				nVertex.z = box.min.z;
			}

			pf = p.distance(pVertex);
			nf = p.distance(nVertex);
			if (pf < 0)
				return FrustumResult::OUTSIDE;
			if (nf < 0)
				allInside = false;
		}

		return allInside ? FrustumResult::INSIDE : FrustumResult::PARTIAL;
	}
};
