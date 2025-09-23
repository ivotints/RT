#pragma once
#include "glsl.hpp"

/*	mat2 mat2::outerProduct(vec2 v0, vec2 v1) {
		return mat2(v0 * v1.x, v0 * v1.y);
	} */

namespace glsl {
	/**
	 * @brief Multiply matrix v0 by matrix v1 component-wise
	 * @tparam m0 is a matrix (mat2, mat3, mat4)
	 * @tparam m1 is a matrix (mat2, mat3, mat4)
	 * @attention The parameters must be of the same type.
	 * @return result[i][j] is the scalar product of m0[i][j] and m1[i][j]
	*/
	template <typename T>
	inline T matrixCompMult(T m0, T m1) {
		T m;
		if constexpr (std::is_same_v<T, mat2>) {
			m[0] = m0[0] * m1[0];
			m[1] = m0[1] * m1[1];
		} else if constexpr (std::is_same_v<T, mat3>) {
			m[0] = m0[0] * m1[0];
			m[1] = m0[1] * m1[1];
			m[2] = m0[2] * m1[2];
		} else if constexpr (std::is_same_v<T, mat4>) {
			// SSE4_1 is implemented via vec4 * vec4
			m[0] = m0[0] * m1[0];
			m[1] = m0[1] * m1[1];
			m[2] = m0[2] * m1[2];
			m[3] = m0[3] * m1[3];
		} else {
			static_assert(false, "Unsupported matrix type for matrixCompMult function");
		}
		return m;
	};

	/**
	 * @brief Treats the first parameter c as a column vector
	 * @brief (matrix with one column) and the second
	 * @brief parameter r as a row vector (matrix with one
	 * @brief row) and does a linear algebraic matrix multiply c * r
	 * @tparam c is a column vector (vec2, vec3, vec4)
	 * @tparam r is a row vector (vec2, vec3, vec4)
	 * @return a matrix whose number of rows is
	 * @return the number of components in c and whose
	 * @return number of columns is the number of
	 * @return components in r.
	*/
	template <typename T>
	inline auto outerProduct(T c, T r) {
		if constexpr (std::is_same_v<T, vec2>) {
			return mat2(c * r.x, c * r.y);
		} else if constexpr (std::is_same_v<T, vec3>) {
			return mat3(c * r.x, c * r.y, c * r.z);
		} else if constexpr (std::is_same_v<T, vec4>) {
			// SSE4_1 is implemented via vec4 * scalar
			return mat4(c * r.x, c * r.y, c * r.z, c * r.w);
		} else {
			static_assert(false, "Unsupported vector type for outerProduct function");
		}
	};

	/*Returns a matrix that is the transpose of m. The
	input matrix m is not modified.*/
	template <typename T>
	inline T transpose(T m) {
		if constexpr (std::is_same_v<T, mat2>) {
			return mat2(m[0][0], m[1][0],
						m[0][1], m[1][1]);
		} else if constexpr (std::is_same_v<T, mat3>) {
			return mat3(m[0][0], m[1][0], m[2][0],
						m[0][1], m[1][1], m[2][1],
						m[0][2], m[1][2], m[2][2]);
		} else if constexpr (std::is_same_v<T, mat4>) {
			// SSE4_1 is not required
			return mat4(m[0][0], m[1][0], m[2][0], m[3][0],
						m[0][1], m[1][1], m[2][1], m[3][1],
						m[0][2], m[1][2], m[2][2], m[3][2],
						m[0][3], m[1][3], m[2][3], m[3][3]);
		} else {
			static_assert(false, "Unsupported matrix type for outerProduct function");
		}
	};

	/*
	Returns the determinant of m.
	*/
	float determinant(mat2 m) {
		(void)m;
		return 0.f;
	};
	
	/*
	Returns a matrix that is the inverse of m. The
	input matrix m is not modified. The values in the
	returned matrix are undefined if m is singular
	or poorly-conditioned (nearly singular).
	*/
	mat2 inverse(mat2 m) {
		(void)m;
		return mat2();
	};
}
