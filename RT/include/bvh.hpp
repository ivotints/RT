#pragma once

#include "GLSL/glsl.hpp"

struct AABB {
	glsl::vec4 min;
	glsl::vec4 max;

	AABB() {}

	AABB(const glsl::vec4& mi, const glsl::vec4& ma)
		: min(mi), max(ma) {}

	glsl::vec4 center() const {
		return (min + max) * 0.5f;
	}

	glsl::vec4 size() const {
		return max - min;
	}

	void expand(const AABB& other) {
		min.x = std::min(min.x, other.min.x);
		min.y = std::min(min.y, other.min.y);
		min.z = std::min(min.z, other.min.z);

		max.x = std::max(max.x, other.max.x);
		max.y = std::max(max.y, other.max.y);
		max.z = std::max(max.z, other.max.z);
	}
};

class BVH
{
private:
public:
	BVH();
	virtual ~BVH();
};
