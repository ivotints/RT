#pragma once

#include "GLSL/types.hpp"
#include "GLSL/vec2.hpp"

namespace glsl {
	template<>
	struct vec<3> {
		union {
			struct { float x, y, z; };
			struct { float r, g, b; };
			struct { float s, t, p; };
			float data[3];
		};

		CUDA_DEVICE static int length(){return 3;};

		CUDA_DEVICE vec()
			: x(0.f), y(0.f), z(0.f)
		{};

		CUDA_DEVICE vec(float _x, float _y, float _z)
			: x(_x), y(_y), z(_z)
		{}

		CUDA_DEVICE vec(const vec2& v, float _z);

		CUDA_DEVICE vec(float _x, const vec2& v);

		CUDA_DEVICE vec(const vec3& v)
			: x(v.x), y(v.y), z(v.z)
		{};

		CUDA_DEVICE vec(const vec4& v);

		CUDA_DEVICE vec(float scalar)
			: x(scalar), y(scalar), z(scalar)
		{};

		CUDA_DEVICE float& operator[](int i) {
			switch(i) {
			case 0:
			case 1:
			case 2:
				return this->data[i];
			default:
				return this->data[0];
			};
		};

		CUDA_DEVICE float const& operator[](int i) const {
			switch(i) {
			case 0:
			case 1:
			case 2:
				return this->data[i];
			default:
				return this->data[0];
			};
		};

		CUDA_DEVICE bool operator==(const vec3& v) const {
			vec3 result = *this - v;
			return std::fabs(result.x) < FLT_EPSILON &&
			std::fabs(result.y) < FLT_EPSILON  &&
			std::fabs(result.z) < FLT_EPSILON;
		};

		CUDA_DEVICE bool operator!=(const vec3& v) const {
			return !(*this == v);
		};

		CUDA_DEVICE vec3& operator=(const vec3& v) {
			this->x = v.x;
			this->y = v.y;
			this->z = v.z;
			return *this;
		}

		CUDA_DEVICE vec3 operator+(const vec3& v) const {
			return vec3(this->x + v.x, this->y + v.y, this->z + v.z);
		};

		CUDA_DEVICE vec3 operator-(const vec3& v) const {
			return vec3(this->x - v.x, this->y - v.y, this->z - v.z);
		};

		CUDA_DEVICE vec3 operator*(const vec3& v) const {
			return vec3(this->x * v.x, this->y * v.y, this->z * v.z);
		};

		CUDA_DEVICE vec3 operator/(const vec3& v) const {
			return vec3(this->x / v.x, this->y / v.y, this->z / v.z);
		};

		CUDA_DEVICE vec3 operator-() const {
			return vec3(-this->x, -this->y, -this->z);
		};

		CUDA_DEVICE vec3 operator+(float scalar) const {
			return vec3(this->x + scalar, this->y + scalar, this->z + scalar);
		};

		CUDA_DEVICE vec3 operator-(float scalar) const {
			return vec3(this->x - scalar, this->y - scalar, this->z - scalar);
		};

		CUDA_DEVICE vec3 operator*(float scalar) const {
			return vec3(this->x * scalar, this->y * scalar, this->z * scalar);
		};

		CUDA_DEVICE vec3 operator/(float scalar) const {
			return vec3(this->x / scalar, this->y / scalar, this->z / scalar);
		};
	};
}
