#pragma once

#include <cassert> 
#include "aabb.hpp"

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

	inline void build(const glsl::mat4& VP) {
		planes[(size_t)PlaneId::Left]   = makePlane(VP[3] + VP[0]);
		planes[(size_t)PlaneId::Right]  = makePlane(VP[3] - VP[0]);
		planes[(size_t)PlaneId::Bottom] = makePlane(VP[3] + VP[1]);
		planes[(size_t)PlaneId::Top]	= makePlane(VP[3] - VP[1]);
		planes[(size_t)PlaneId::Near]   = makePlane(VP[3] + VP[2]);
		planes[(size_t)PlaneId::Far]	= makePlane(VP[3] - VP[2]);
		
		for (const auto& p : planes) {
			assert(abs(length(p.normal) - 1.0f) < FLT_EPSILON);
		}
	}

	// -----------------------------
	// intersects(AABB)
	// -----------------------------
	FrustumResult intersects(const AABB& box) const {
		bool allInside = true;

		for (size_t i = 0; i < 6; ++i) {
			const Plane& p = planes[i];

			// positive/negative vertex
			glsl::vec3 pVertex = box.min;
			glsl::vec3 nVertex = box.max;

			if (p.normal.x >= 0) { pVertex.x = box.max.x; nVertex.x = box.min.x; }
			if (p.normal.y >= 0) { pVertex.y = box.max.y; nVertex.y = box.min.y; }
			if (p.normal.z >= 0) { pVertex.z = box.max.z; nVertex.z = box.min.z; }

			if (p.distance(pVertex) < 0)
				return FrustumResult::OUTSIDE;

			if (p.distance(nVertex) < 0)
				allInside = false;
		}

		return allInside ? FrustumResult::INSIDE : FrustumResult::PARTIAL;
	}
};
