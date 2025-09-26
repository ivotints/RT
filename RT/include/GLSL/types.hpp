#pragma once

#include <limits>
#include <cmath>
#include <cfloat>
#include <cstring>
#include "cuda_simd.hpp"
#include "ANSI_color_codes.hpp"

#define STR_HELPER(x) #x
#define STR(x) STR_HELPER(x)

#define FLOAT 1
#define DOUBLE 2

#define MATH_TYPENAME DOUBLE

#if MATH_TYPENAME == FLOAT
	#define _TYPENAME float
#elif  MATH_TYPENAME == DOUBLE
	#define _TYPENAME double
#endif

namespace glsl {
	template<int L, typename T>
	struct vec;
	template<int C, int R, typename T>
	struct mat;

	typedef vec<2, _TYPENAME> vec2;
	typedef vec<3, _TYPENAME> vec3;
	typedef vec<4, _TYPENAME> vec4;

	typedef mat<2, 2, _TYPENAME> mat2;
	typedef mat<2, 2, _TYPENAME> mat2x2;
	typedef mat<3, 3, _TYPENAME> mat3;
	typedef mat<3, 3, _TYPENAME> mat3x3;
	typedef mat<4, 4, _TYPENAME> mat4;
	typedef mat<4, 4, _TYPENAME> mat4x4;
}
