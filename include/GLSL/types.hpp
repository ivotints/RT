#pragma once

#include <limits>
#include <cmath>
#include <cfloat>
#include <cstring>
#include "cuda_simd.hpp"
#include "ANSI_color_codes.hpp"

namespace glsl {
	template<int L>
	struct vec;
	template<int C, int R>
	struct mat;

	typedef vec<2> vec2;
	typedef vec<3> vec3;
	typedef vec<4> vec4;

	typedef mat<2, 2> mat2;
	typedef mat<2, 2> mat2x2;
	typedef mat<3, 3> mat3;
	typedef mat<3, 3> mat3x3;
	typedef mat<4, 4> mat4;
	typedef mat<4, 4> mat4x4;
}
