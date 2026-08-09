#pragma once

#include <cassert> 
#include <iostream>
#include "aabb.hpp"
#include "basis.hpp"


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

	struct FrustumPlane {
		glsl::vec3 normal;
		float d;

		inline float distance(const glsl::vec3& point) const {
			return glsl::dot(normal, point) + d;
		}
	};

	FrustumPlane planes[6];

	inline FrustumPlane fromPointNormal(const glsl::vec3& point, const glsl::vec3& normal)
	{
		FrustumPlane p;
		p.normal = glsl::normalize(normal);
		p.d = -glsl::dot(p.normal, point);
		return p;
	}

	inline FrustumPlane fromPoints(const glsl::vec3& a, const glsl::vec3& b, const glsl::vec3& c)
	{
		FrustumPlane p;

		glsl::vec3 ab = b - a;
		glsl::vec3 ac = c - a;

		p.normal = glsl::normalize(glsl::cross(ab, ac));
		p.d = -glsl::dot(p.normal, a);

		return p;
	}

	inline void fixPlaneOrientation(FrustumPlane& p, const glsl::vec3& insidePoint)
	{
		if (p.distance(insidePoint) < 0.0f) {
			p.normal = -p.normal;
			p.d	= -p.d;
		}
	}

	inline void buildWorldSpaceFrustum(float tanf_, float aspect, float near, float far, Basis& basis) {
		glsl::vec3 Cn = basis.eye + basis.forward * near;
		glsl::vec3 Cf = basis.eye + basis.forward * far;

		float h_near = 2 * tanf_ * near;
		float w_near = h_near * aspect;

		glsl::vec3 upN = basis.up * (h_near * .5f);
		glsl::vec3 rightN = basis.right * (w_near * .5f);

		glsl::vec3 ntl = Cn + upN - rightN;
		glsl::vec3 ntr = Cn + upN + rightN;
		glsl::vec3 nbl = Cn - upN - rightN;
		glsl::vec3 nbr = Cn - upN + rightN;

		planes[(size_t)PlaneId::Left]	= fromPoints(basis.eye, nbl, ntl);
		planes[(size_t)PlaneId::Right]	= fromPoints(basis.eye, ntr, nbr);
		planes[(size_t)PlaneId::Bottom]	= fromPoints(basis.eye, nbr, nbl);
		planes[(size_t)PlaneId::Top]	= fromPoints(basis.eye, ntl, ntr);

		planes[(size_t)PlaneId::Near] = fromPointNormal(Cn, basis.forward);
		planes[(size_t)PlaneId::Far]  = fromPointNormal(Cf, -basis.forward);

		glsl::vec3 inside = basis.eye + basis.forward * (near + 1.f);
		for (auto& plane : planes)
			fixPlaneOrientation(plane, inside);

		// std::cout << "--------------------==================== Space Frustum ====================--------------------" << std::endl;
		// std::cout << "PlaneId::Left: " << planes[(size_t)PlaneId::Left].normal << ", d=" << planes[(size_t)PlaneId::Left].d << std::endl;
		// std::cout << "PlaneId::Right: " << planes[(size_t)PlaneId::Right].normal << ", d=" << planes[(size_t)PlaneId::Right].d << std::endl;
		// std::cout << "PlaneId::Bottom: " << planes[(size_t)PlaneId::Bottom].normal << ", d=" << planes[(size_t)PlaneId::Bottom].d << std::endl;
		// std::cout << "PlaneId::Top: " << planes[(size_t)PlaneId::Top].normal << ", d=" << planes[(size_t)PlaneId::Top].d << std::endl;
		// std::cout << "PlaneId::Near: " << planes[(size_t)PlaneId::Near].normal << ", d=" << planes[(size_t)PlaneId::Near].d << std::endl;
		// std::cout << "PlaneId::Far: " << planes[(size_t)PlaneId::Far].normal << ", d=" << planes[(size_t)PlaneId::Far].d << std::endl;
		
		/*
		// https://www.math3d.org/bZiWebeRu7 - start frustrum
		std::cout << "--------------------==================== https://www.math3d.org/ ====================--------------------" << std::endl;
		std::cout << "PlaneId::Left: "	<< planes[(size_t)PlaneId::Left].normal.x << "x+"
										<< planes[(size_t)PlaneId::Left].normal.y << "y+"
										<< planes[(size_t)PlaneId::Left].normal.z << "z+"
										<< planes[(size_t)PlaneId::Left].d << std::endl;
		std::cout << "PlaneId::Right: " << planes[(size_t)PlaneId::Right].normal.x << "x+"
										<< planes[(size_t)PlaneId::Right].normal.y << "y+"
										<< planes[(size_t)PlaneId::Right].normal.z << "z+"
										<< planes[(size_t)PlaneId::Right].d << std::endl;
		std::cout << "PlaneId::Bottom: "<< planes[(size_t)PlaneId::Bottom].normal.x << "x+"
										<< planes[(size_t)PlaneId::Bottom].normal.y << "y+"
										<< planes[(size_t)PlaneId::Bottom].normal.z << "z+"
										<< planes[(size_t)PlaneId::Bottom].d << std::endl;
		std::cout << "PlaneId::Top: "	<< planes[(size_t)PlaneId::Top].normal.x << "x+"
										<< planes[(size_t)PlaneId::Top].normal.y << "y+"
										<< planes[(size_t)PlaneId::Top].normal.z << "z+"
										<< planes[(size_t)PlaneId::Top].d << std::endl;
		std::cout << "PlaneId::Near: "	<< planes[(size_t)PlaneId::Near].normal.x << "x+"
										<< planes[(size_t)PlaneId::Near].normal.y << "y+"
										<< planes[(size_t)PlaneId::Near].normal.z << "z+"
										<< planes[(size_t)PlaneId::Near].d << std::endl;
		std::cout << "PlaneId::Far: "	<< planes[(size_t)PlaneId::Far].normal.x << "x+"
										<< planes[(size_t)PlaneId::Far].normal.y << "y+"
										<< planes[(size_t)PlaneId::Far].normal.z << "z+"
										<< planes[(size_t)PlaneId::Far].d << std::endl;
		std::cout << "Forward: "		<< basis.forward.x << ","
										<< basis.forward.y << ","
										<< basis.forward.z << ""<< std::endl;
		*/

		// for (auto& plane : planes) {
		// 	float d = plane.distance(inside);
		// 	if (d <= 0)
		// 		std::cout << REDB << "Wrong frustrum! - " << d << RESET << std::endl;
		// 	// assert(d > 0); // ВСЕ должны быть > 0
		// }
	}

	// -----------------------------
	// intersects(AABB)
	// -----------------------------
	FrustumResult intersects(const AABB& box) const {
		bool allInside = true;
		float pf,nf;

		for (size_t i = 0; i < 6; ++i) {
			const FrustumPlane& p = planes[i];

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
