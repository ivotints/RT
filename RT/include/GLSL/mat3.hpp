#pragma once

#include "GLSL/types.hpp"
#include "GLSL/vec3.hpp"

namespace glsl {
	template<>
	struct mat<3, 3> {
		union {
			vec3 column[3];
			float data[9];
		};

		CUDA_DEVICE static int length(){return 3;};

		CUDA_DEVICE mat() :
			column{vec3(), vec3(), vec3()}
		{};

		CUDA_DEVICE mat(vec3 v0, vec3 v1, vec3 v2) :
			column{v0, v1, v2}
		{};

		CUDA_DEVICE mat(const mat3& m) :
			column{vec3(m[0]), vec3(m[1]), vec3(m[2])}
		{};

		CUDA_DEVICE mat(float scalar) :
			column{vec3(scalar, 0.f, 0.f), vec3(0.f, scalar, 0.f), vec3(0.f, 0.f, scalar)}
		{};

		CUDA_DEVICE mat(float x0, float y0, float z0, float x1, float y1, float z1, float x2, float y2, float z2) :
			column{vec3(x0, y0, z0), vec3(x1, y1, z1), vec3(x2, y2, z2)}
		{};

		CUDA_DEVICE  vec3& operator[](int i) {
			switch(i) {
				case 0:
				case 1:
				case 2:
					return this->column[i];
				default:
					return this->column[0];
				};
		};

		CUDA_DEVICE  const vec3& operator[](int i) const {
			switch(i) {
				case 0:
				case 1:
				case 2:
					return this->column[i];
				default:
					return this->column[0];
				};
		};

		CUDA_DEVICE bool operator==(const mat3& m) const {
			return (*this)[0] == m[0] &&
				(*this)[1] == m[1] &&
				(*this)[2] == m[2];
		};

		CUDA_DEVICE bool operator!=(const mat3& m) const {
			return !(*this == m);
		};

		CUDA_DEVICE mat3& operator=(const mat3& m) {
			(*this)[0] = m[0];
			(*this)[1] = m[1];
			(*this)[2] = m[2];
			return *this;
		};

		CUDA_DEVICE mat3 operator+(const mat3& m) const {
			return mat3((*this)[0] + m[0],
				(*this)[1] + m[1],
				(*this)[2] + m[2]);
		};

		CUDA_DEVICE mat3 operator-(const mat3& m) const {
			return mat3((*this)[0] - m[0],
				(*this)[1] - m[1],
				(*this)[2] - m[2]);
		};

		/**
		 * r[0].x = m[0].x * n[0].x + m[1].x * n[0].y + m[2].x * n[0].z;
		 * r[0].y = m[0].y * n[0].x + m[1].y * n[0].y + m[2].y * n[0].z;
		 * r[0].z = m[0].z * n[0].x + m[1].z * n[0].y + m[2].z * n[0].z;
		 * 
		 * r[1].x = m[0].x * n[1].x + m[1].x * n[1].y + m[2].x * n[1].z;
		 * r[1].y = m[0].y * n[1].x + m[1].y * n[1].y + m[2].y * n[1].z;
		 * r[1].z = m[0].z * n[1].x + m[1].z * n[1].y + m[2].z * n[1].z;
		 * 
		 * r[2].x = m[0].x * n[2].x + m[1].x * n[2].y + m[2].x * n[2].z;
		 * r[2].y = m[0].y * n[2].x + m[1].y * n[2].y + m[2].y * n[2].z;
		 * r[2].z = m[0].z * n[2].x + m[1].z * n[2].y + m[2].z * n[2].z;
		 */
		CUDA_DEVICE mat3 operator*(const mat3& m) const {
			return mat3(
				// column 0
				(*this)[0][0] * m[0][0] + (*this)[1][0] * m[0][1] + (*this)[2][0] * m[0][2],
				(*this)[0][1] * m[0][0] + (*this)[1][1] * m[0][1] + (*this)[2][1] * m[0][2],
				(*this)[0][2] * m[0][0] + (*this)[1][2] * m[0][1] + (*this)[2][2] * m[0][2],
				// column 1
				(*this)[0][0] * m[1][0] + (*this)[1][0] * m[1][1] + (*this)[2][0] * m[1][2],
				(*this)[0][1] * m[1][0] + (*this)[1][1] * m[1][1] + (*this)[2][1] * m[1][2],
				(*this)[0][2] * m[1][0] + (*this)[1][2] * m[1][1] + (*this)[2][2] * m[1][2],
				// column 2
				(*this)[0][0] * m[2][0] + (*this)[1][0] * m[2][1] + (*this)[2][0] * m[2][2],
				(*this)[0][1] * m[2][0] + (*this)[1][1] * m[2][1] + (*this)[2][1] * m[2][2],
				(*this)[0][2] * m[2][0] + (*this)[1][2] * m[2][1] + (*this)[2][2] * m[2][2]
			);
		};

		CUDA_DEVICE mat3 operator/(const mat3& m) const {
			return mat3((*this)[0] / m[0],
				(*this)[1] / m[1],
				(*this)[2] / m[2]);
		};

		CUDA_DEVICE mat3 operator-() const {
			return mat3(-(*this)[0], -(*this)[1], -(*this)[2]);
		};

		CUDA_DEVICE mat3 operator+(const float scalar) const {
			return mat3((*this)[0] + scalar,
				(*this)[1] + scalar,
				(*this)[2] + scalar);
		};

		CUDA_DEVICE mat3 operator-(const float scalar) const {
			return mat3((*this)[0] - scalar,
				(*this)[1] - scalar,
				(*this)[2] - scalar);
		};

		CUDA_DEVICE mat3 operator*(const float scalar) const {
			return mat3((*this)[0] * scalar,
				(*this)[1] * scalar,
				(*this)[2] * scalar);
		};

		CUDA_DEVICE mat3 operator/(const float scalar) const {
			return mat3((*this)[0] / scalar,
				(*this)[1] / scalar,
				(*this)[2] / scalar);
		};

		CUDA_DEVICE vec3 operator*(const vec3& v) const {
			return vec3(
				(*this)[0][0] * v[0] + (*this)[1][0] * v[1] + (*this)[2][0] * v[2],
				(*this)[0][1] * v[0] + (*this)[1][1] * v[1] + (*this)[2][1] * v[2],
				(*this)[0][2] * v[0] + (*this)[1][2] * v[1] + (*this)[2][2] * v[2]
			);
		};
	};
}
