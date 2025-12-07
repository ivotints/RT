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

		CUDA_DEVICE inline static int length(){return 3;};
		// CUDA_DEVICE inline static int getMaxIndex(){return length() - 1;};

		CUDA_DEVICE vec();
		CUDA_DEVICE vec(float, float, float);
		CUDA_DEVICE vec(float [3]);
		CUDA_DEVICE vec(const vec3&);
		CUDA_DEVICE vec(float);
		CUDA_DEVICE vec(const vec2&, float);
		CUDA_DEVICE vec(float, const vec2&);
		CUDA_DEVICE vec(const vec4&);

		CUDA_DEVICE float& operator[](int i) {
			return data[i];
		}

		CUDA_DEVICE const float& operator[](int i) const {
			return data[i];
		}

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

		CUDA_DEVICE vec3& operator+=(const vec3& v) {
			this->x += v.x;
			this->y += v.y;
			this->z += v.z;
			return *this;
		};

		CUDA_DEVICE vec3 operator-(const vec3& v) const {
			return vec3(this->x - v.x, this->y - v.y, this->z - v.z);
		};

		CUDA_DEVICE vec3& operator-=(const vec3& v) {
			this->x -= v.x;
			this->y -= v.y;
			this->z -= v.z;
			return *this;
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

		CUDA_DEVICE vec3 operator*(const mat3&) const;
	};
}
