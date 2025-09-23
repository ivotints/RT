#pragma once
#include "glsl.hpp"

namespace glsl {
	/**
	 * @brief Returns the length of a vector
	 * @tparam v is a vector (vec2, vec3 or vec4)
	 * @return sqrt( v.x² + v.y² + … )
	*/
	template <typename T>
	inline auto length(const T& v) {
		return std::sqrt(dot(v, v));
	};

	/**
	 * @brief Returns the distance between v0 and v1
	 * @tparam v0 is a vector (vec2, vec3 or vec4)
	 * @tparam v1 is a vector (vec2, vec3 or vec4)
	 * @attention The parameters must be of the same type.
	 * @return length(v0 - v1)
	*/
	template <typename T>
	inline auto distance(const T& v0, const T& v1) {
		return glsl::length(v0 - v1);
	}

	/**
	 * @brief Returns the dot product of v0 and v1
	 * @tparam v0 is a vector (vec2, vec3 or vec4)
	 * @tparam v1 is a vector (vec2, vec3 or vec4)
	 * @attention The parameters must be of the same type.
	 * @return v0.x · v1.x + v0.y · v1.y + …
	*/
	template <typename T>
	inline auto dot(const T& v0, const T& v1) {
		using ParameterType = decltype(v0);
		ParameterType _dot;
		if constexpr (std::is_same_v<T, vec2>) {
			_dot = v0.x * v1.x + v0.y * v1.y;
		} else if constexpr (std::is_same_v<T, vec3>) {
			_dot = v0.x * v1.x + v0.y * v1.y + v0.z * v1.z;
		} else if constexpr (std::is_same_v<T, vec4>) {
			#ifdef SSE4_1
				__m128 a = _mm_load_ps(&v0);
				__m128 b = _mm_load_ps(&v1);
				__m128 r = _mm_dp_ps(a, b, 0xF1);
				_dot = _mm_cvtss_f32(r);
			#else
				_dot = v0.x * v1.x + v0.y * v1.y + v0.z * v1.z + v0.w * v1.w;
			#endif
		} else {
			static_assert(false, "Unsupported vector type for length function");
		}
		return _dot;
	}

	/**
	 * @brief Returns the cross product of v0 and v1
	 * @tparam v0 is a vector vec3
	 * @tparam v1 is a vector vec3
	 * @return v0.y · v1.z - v1.y · v0.z, v0.z · v1.x - v1.z · v0.x, v0.x · v1.y - v1.x · v0.y
	*/
	inline vec3 cross(vec3& v0, vec3& v1);

	// Returns a vector in the same direction as x but with a length of 1, i.e. x / length(x).
	/**
	 * @brief Returns the length of a vector
	 * @tparam v is a vector (vec2, vec3 or vec4)
	 * @return sqrt( v.x² + v.y² + … )
	*/
	template <typename T>
	inline auto  normalize(const T& v) {
		using ParameterType = decltype(v);
		using ComponentType = decltype(v.x);
		ComponentType _epsilon std::numeric_limits<ComponentType>::epsilon();
		ComponentType len = glsl::length(v);

		if (len < _epsilon) {
			if constexpr (std::is_same_v<T, vec2>) {
				return vec2(0, 0);
			} else if constexpr (std::is_same_v<T, vec3>) {
				return vec3(0, 0, 0);
			} else if constexpr (std::is_same_v<T, vec4>) {
				return vec3(0, 0, 0, 0);
			} else {
				static_assert(false, "Unsupported vector type for length function");
			}
		}

		ParameterType _v;
		if constexpr (std::is_same_v<T, vec2>) {
			_v.x = v.x / len;
			_v.y = v.y / len;
		} else if constexpr (std::is_same_v<T, vec3>) {
			_v.x = v.x / len;
			_v.y = v.y / len;
			_v.z = v.z / len;
		} else if constexpr (std::is_same_v<T, vec4>) {
			#ifdef SSE4_1
				__m128 a = _mm_load_ps(&v);
				__m128 s = _mm_set1_ps(len);
				__m128 r = _mm_div_ps(a, s);
				alignas(16) float out[4];
				_mm_store_ps(out, r);
				_v.x = out[0];
				_v.y = out[1];
				_v.z = out[2];
				_v.w = out[3];
			#else
				_v.x = v.x / len;
				_v.y = v.y / len;
				_v.z = v.z / len;
				_v.w = v.w / len;
			#endif
		} else {
			static_assert(false, "Unsupported vector type for length function");
		}
		return _v;
	};
};
