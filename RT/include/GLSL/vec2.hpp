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

		CUDA_DEVICE static int length(){return 2;};

		CUDA_DEVICE vec()
			: x(0.f), y(0.f)
		{};

		CUDA_DEVICE vec(float _x, float _y)
			: x(_x), y(_y)
		{}

		CUDA_DEVICE vec(const vec2& v)
			: x(v.x), y(v.y)
		{};

		CUDA_DEVICE vec(const vec3& v);

		CUDA_DEVICE vec(const vec4& v);

		CUDA_DEVICE vec(float scalar)
			: x(scalar), y(scalar)
		{};

		CUDA_DEVICE float& operator[](int i) {
			switch(i) {
			case 0:
			case 1:
				return this->data[i];
			default:
				return this->data[0];
			};
		};

		CUDA_DEVICE float const& operator[](int i) const {
			switch(i) {
			case 0:
			case 1:
				return this->data[i];
			default:
				return this->data[0];
			};
		};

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
	};
}
