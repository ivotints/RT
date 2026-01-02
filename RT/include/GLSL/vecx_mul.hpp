#pragma once

#include "GLSL/types.hpp"
#include "GLSL/mat2.hpp"
#include "GLSL/mat3.hpp"
#include "GLSL/mat4.hpp"
#include "GLSL/geometric.hpp"

namespace glsl {
	CUDA_DEVICE vec2 vec2::operator*(const mat2& m) const {
		return vec2(dot(*this, m[0]), dot(*this, m[1]));
	};

	CUDA_DEVICE vec3 vec3::operator*(const mat3& m) const {
		return vec3(dot(*this, m[0]), dot(*this, m[1]), dot(*this, m[2]));
	};

	CUDA_DEVICE vec4 vec4::operator*(const mat4& _m) const {
		return vec4(dot(*this, _m[0]), dot(*this, _m[1]), dot(*this, _m[2]), dot(*this, _m[3]));
	};
};
