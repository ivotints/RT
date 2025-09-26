#pragma once

#include <limits>
#include <cmath>
#include <cfloat>
#include <cstring>
#include "cuda_simd.hpp"

namespace glsl {
	template<int L, typename T>
	struct vec;
	template<int C, int R, typename T>
	struct mat;

	typedef vec<2, float> vec2;
	typedef vec<3, float> vec3;
	typedef vec<4, float> vec4;

	typedef mat<2, 2, float> mat2;
	typedef mat<3, 3, float> mat3;
	typedef mat<4, 4, float> mat4;
}
