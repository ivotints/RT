#pragma once
#include "GLSL/glsl.hpp"

namespace glsl {
	/**
	 * @brief Multiply matrix v0 by matrix v1 component-wise
	 * @tparam m0 is a matrix (mat2, mat3, mat4)
	 * @tparam m1 is a matrix (mat2, mat3, mat4)
	 * @attention The parameters must be of the same type.
	 * @return result[i][j] is the scalar product of m0[i][j] and m1[i][j]
	*/
	template<int C, int R>
	CUDA_DEVICE mat<C, R> matrixCompMult(const mat<C, R>& m0, const mat<C, R>& m1) {
		mat<C, R> result;
		for (int i = 0; i < C; ++i) {
			result[i] = m0[i] * m1[i];
		}
		return result;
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
	template <int C, int R>
	CUDA_DEVICE auto outerProduct(const vec<C>& c, const vec<R>& r) {
		mat<C, R> result;
		for (int j = 0; j < R; ++j) {
			result[j] = c * r[j];
		}
		return result;
	};

	/*Returns a matrix that is the transpose of m. The
	input matrix m is not modified.*/
	template <int C, int R>
	CUDA_DEVICE auto transpose(const mat<C, R>& m) {
		mat<R, C> result;
		for (int i = 0; i < C; ++i) {
			for (int j = 0; j < R; ++j) {
				result[j][i] = m[i][j];
			}
		}
		return result;
	};

	/*
	Returns the determinant of m.
	*/
	template <int C, int R>
	CUDA_DEVICE float determinant(const mat<C, R>& m) {
		(void)m;
		return 0.f;
	};

	/*
	Returns a matrix that is the inverse of m. The
	input matrix m is not modified. The values in the
	returned matrix are undefined if m is singular
	or poorly-conditioned (nearly singular).
	*/
	template <int C, int R>
	CUDA_DEVICE auto inverse(const mat<C, R>& m) {
		(void)m;
		return mat<C, R>();
	};
}
