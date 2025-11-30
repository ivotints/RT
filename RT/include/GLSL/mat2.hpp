#pragma once

#include "GLSL/types.hpp"
#include "GLSL/vec2.hpp"

namespace glsl {
	template<>
	struct alignas(16) mat<2, 2> {
		union {
			vec2 column[2];
			float data[4];
		};

		CUDA_DEVICE inline static int length(){return 2;};

		CUDA_DEVICE mat() :
			column{vec2(), vec2()}
		{};

		CUDA_DEVICE mat(vec2 v0, vec2 v1) :
			column{v0, v1}
		{};

		CUDA_DEVICE mat(const mat2& m) :
			column{vec2(m[0]), vec2(m[1])}
		{};

		CUDA_DEVICE mat(float scalar) :
			column{vec2(scalar, 0.f), vec2(0.f, scalar)}
		{};

		CUDA_DEVICE mat(float x0, float y0, float x1, float y1) :
			column{vec2(x0, y0), vec2(x1, y1)}
		{};

		CUDA_DEVICE mat(float f1[2], float f2[2]) :
			column{vec2(f1[0], f1[1]), vec2(f2[0], f2[1])}
		{};

		CUDA_DEVICE mat(float f[4]) :
			column{vec2(f[0], f[1]), vec2(f[2], f[3])}
		{};

		CUDA_DEVICE  vec2& operator[](int i) {
			return column[i];
		};

		CUDA_DEVICE  const vec2& operator[](int i) const {
			return column[i];
		};

		CUDA_DEVICE bool operator==(const mat2& m) const {
			return (*this)[0] == m[0] &&
				(*this)[1] == m[1];
		};

		CUDA_DEVICE bool operator!=(const mat2& m) const {
			return !(*this == m);
		};

		CUDA_DEVICE mat2& operator=(const mat2& m) {
			(*this)[0] = m[0];
			(*this)[1] = m[1];
			return *this;
		};

		CUDA_DEVICE mat2 operator+(const mat2& m) const {
			return mat2((*this)[0] + m[0],
				(*this)[1] + m[1]);
		};

		CUDA_DEVICE mat2 operator-(const mat2& m) const {
			return mat2((*this)[0] - m[0],
				(*this)[1] - m[1]);
		};

		CUDA_DEVICE mat2 operator*(const mat2& m) const {
			return mat2(
				// column 0
				(*this)[0][0] * m[0][0] + (*this)[1][0] * m[0][1],
				(*this)[0][1] * m[0][0] + (*this)[1][1] * m[0][1],
				// column 1
				(*this)[0][0] * m[1][0] + (*this)[1][0] * m[1][1],
				(*this)[0][1] * m[1][0] + (*this)[1][1] * m[1][1]
			);
		};

		CUDA_DEVICE mat2 operator/(const mat2& m) const {
			return mat2((*this)[0] / m[0],
				(*this)[1] / m[1]);
		};

		CUDA_DEVICE mat2 operator-() const {
			return mat2(-(*this)[0], -(*this)[1]);
		};

		CUDA_DEVICE mat2 operator+(const float scalar) const {
			return mat2((*this)[0] + scalar,
				(*this)[1] + scalar);
		};

		CUDA_DEVICE mat2 operator-(const float scalar) const {
			return mat2((*this)[0] - scalar,
				(*this)[1] - scalar);
		};

		CUDA_DEVICE mat2 operator*(const float scalar) const {
			return mat2((*this)[0] * scalar,
				(*this)[1] * scalar);
		};

		CUDA_DEVICE mat2 operator/(const float scalar) const {
			return mat2((*this)[0] / scalar,
				(*this)[1] / scalar);
		};

		CUDA_DEVICE vec2 operator*(const vec2& v) const {
			return vec2(
				(*this)[0][0] * v[0] + (*this)[1][0] * v[1],
				(*this)[0][1] * v[0] + (*this)[1][1] * v[1]
			);
		};
	};
}
