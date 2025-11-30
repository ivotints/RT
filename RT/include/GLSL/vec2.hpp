#pragma once

#include "GLSL/types.hpp"

namespace glsl {
	template<>
	struct vec<2> {
		union {
			struct { float x, y; };
			struct { float r, g; };
			struct { float s, t; };
			float data[2];
	   	};

		CUDA_DEVICE inline static int length(){return 2;};
		// CUDA_DEVICE inline static int getMaxIndex(){return length() - 1;};

		CUDA_DEVICE vec();
		CUDA_DEVICE vec(float, float);
		CUDA_DEVICE vec(float [2]);
		CUDA_DEVICE vec(const vec2&);
		CUDA_DEVICE vec(float);
		CUDA_DEVICE vec(const vec3&);
		CUDA_DEVICE vec(const vec4&);

		CUDA_DEVICE float& operator[](int i) {
			return data[i];
		}

		CUDA_DEVICE const float& operator[](int i) const {
			return data[i];
		}

		CUDA_DEVICE bool operator==(const vec2& v) const {
			vec2 result = *this - v;
			return std::fabs(result.x) < FLT_EPSILON &&
			std::fabs(result.y) < FLT_EPSILON;
		};

		CUDA_DEVICE bool operator!=(const vec2& v) const {
			return !(*this == v);
		};

		CUDA_DEVICE vec2& operator=(const vec2& v) {
			this->x = v.x;
			this->y = v.y;
			return *this;
		}

		CUDA_DEVICE vec2 operator+(const vec2& v) const {
			return vec2(this->x + v.x, this->y + v.y);
		};

		CUDA_DEVICE vec2 operator-(const vec2& v) const {
			return vec2(this->x - v.x, this->y - v.y);
		};

		CUDA_DEVICE vec2 operator*(const vec2& v) const {
			return vec2(this->x / v.x, this->y / v.y);
		};

		CUDA_DEVICE vec2 operator/(const vec2& v) const {
			return vec2(this->x / v.x, this->y / v.y);
		};

		CUDA_DEVICE vec2 operator-() const {
			return vec2(-this->x, -this->y);
		};

		CUDA_DEVICE vec2 operator+(const float scalar) const {
			return vec2(this->x + scalar, this->y + scalar);
		};

		CUDA_DEVICE vec2 operator-(const float scalar) const {
			return vec2(this->x - scalar, this->y - scalar);
		};

		CUDA_DEVICE vec2 operator*(const float scalar) const {
			return vec2(this->x * scalar, this->y * scalar);
		};

		CUDA_DEVICE vec2 operator/(const float scalar) const {
			return vec2(this->x / scalar, this->y / scalar);
		};

		CUDA_DEVICE vec2 operator*(const mat2&) const;
	};
}
