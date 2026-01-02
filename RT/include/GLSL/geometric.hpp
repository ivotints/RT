#pragma once
#include "GLSL/glsl.hpp"

namespace glsl {
	/**
	 * @brief Returns the length of a vector
	 * @tparam v is a vector (vec2, vec3 or vec4)
	 * @return sqrt( v.x² + v.y² + … )
	*/
	template <int L>
	CUDA_DEVICE auto length(const vec<L>& v) {
		return std::sqrt(dot(v, v));
	};

	/**
	 * @brief Returns the distance between v0 and v1
	 * @tparam v0 is a vector (vec2, vec3 or vec4)
	 * @tparam v1 is a vector (vec2, vec3 or vec4)
	 * @attention The parameters must be of the same type.
	 * @return length(v0 - v1)
	*/
	template <int L>
	CUDA_DEVICE auto distance(const vec<L>& v0, const vec<L>& v1) {
		return length(v0 - v1);
	}

	/**
	 * @brief Returns the dot product of v0 and v1
	 * @tparam v0 is a vector (vec2, vec3 or vec4)
	 * @tparam v1 is a vector (vec2, vec3 or vec4)
	 * @attention The parameters must be of the same type.
	 * @return v0.x · v1.x + v0.y · v1.y + …
	*/
	template <int L>
	CUDA_DEVICE auto dot(const vec<L>& v0, const vec<L>& v1) {
		if constexpr (L == 2 || L == 3) {
			vec<L> tmp = v0 * v1;
			if constexpr (L == 2) 
				return tmp.x + tmp.y;
			else if constexpr (L == 3)
				return tmp.x + tmp.y + tmp.z;
		} else if constexpr (L == 4) {
			#ifdef SSE4_1
				__m128 a = _mm_load_ps(v0.data);
				__m128 b = _mm_load_ps(v1.data);
				__m128 r = _mm_dp_ps(a, b, 0xFF);
				return _mm_cvtss_f32(r);
			#else
				vec<4> tmp = v0 * v1;
				return tmp.x + tmp.y + tmp.z + tmp.w;
			#endif
		}
		return 0.f;
	}

	/**
	 * @brief Returns the cross product of v0 and v1
	 * @param v0 is a vector vec3
	 * @param v1 is a vector vec3
	 * @return v0.y · v1.z - v1.y · v0.z, v0.z · v1.x - v1.z · v0.x, v0.x · v1.y - v1.x · v0.y
	*/
	CUDA_DEVICE  vec3 cross(const vec3& v0, const vec3& v1) {	
		return vec3{v0.y * v1.z - v1.y * v0.z, v0.z * v1.x - v1.z * v0.x, v0.x * v1.y - v1.x * v0.y};
	};

	// Returns a vector in the same direction as x but with a length of 1, i.e. x / length(x).
	/**
	 * @brief Returns the length of a vector
	 * @tparam v is a vector (vec2, vec3 or vec4)
	 * @return sqrt( v.x² + v.y² + … )
	*/
	template <int L>
	CUDA_DEVICE auto  normalize(const vec<L>& v) {
		float len = length(v);
		if (len < FLT_EPSILON) {
			return vec<L>();
		}
		return v / len;
	};
}
