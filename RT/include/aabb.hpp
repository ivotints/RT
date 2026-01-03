#pragma once

#include <vector>
#include "GLSL/glsl.hpp"

struct AABB {
	glsl::vec4 min;
	glsl::vec4 max;
	std::vector<glsl::vec4> verteces_w;

	AABB() {}

	AABB(const glsl::vec4& mi, const glsl::vec4& ma)
		: min(mi), max(ma) {}

	void reset() {
		min = glsl::vec4( FLT_MAX,  FLT_MAX,  FLT_MAX, 1.0f);
		max = glsl::vec4(-FLT_MAX, -FLT_MAX, -FLT_MAX, 1.0f);
	}

	glsl::vec4 center() const {
		return (min + max) * 0.5f;
	}

	glsl::vec4 size() const {
		return max - min;
	}

	void expand(const AABB& other) {
		min = min.min(other.min);
		max = max.max(other.max);
	}

	// Расширение AABB одной вершиной
	void expand(const glsl::vec4& v) {
		min = min.min(v);
		max = max.max(v);
	}
};
