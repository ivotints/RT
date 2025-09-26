#pragma once

#include "GLSL/types.hpp"

#pragma message "Compiling GLSL for " GRNB STR(_TYPENAME) RESET " type"

namespace glsl {
	template<typename T>
	struct vec<2, T> {
		union {
			struct { T x, y; };
			struct { T r, g; };
			struct { T s, t; };
			T data[2];
	   	};

		CUDA_DEVICE static constexpr int length(){return 2;};

		CUDA_DEVICE vec()
			: x(0), y(0)
		{};

		CUDA_DEVICE vec(T _x, T _y)
			: x(_x), y(_y)
		{}

		CUDA_DEVICE vec(const vec<2, T>& v)
			: x(v.x), y(v.y)
		{};

		CUDA_DEVICE vec(const vec<3, T>& v)
			: x(v.x), y(v.y)
		{};

		CUDA_DEVICE vec(T scalar)
			: x(scalar), y(scalar)
		{};

		CUDA_DEVICE vec(const vec<4, T>& v)
			: x(v.x), y(v.y)
		{};

		CUDA_DEVICE inline T & operator[](int i) {
			switch(i) {
			case 0:
			case 1:
				return this->data[i];
			default:
				return this->data[0];
			};
		};

		CUDA_DEVICE inline T const& operator[](int i) const {
			switch(i) {
			case 0:
			case 1:
				return this->data[i];
			default:
				return this->data[0];
			};
		};

		CUDA_DEVICE bool operator==(const vec<2, T>& v) const {
			vec<2, T> result = *this - v;
			return std::fabs(result.x) < std::numeric_limits<T>::epsilon() &&
			std::fabs(result.y) < std::numeric_limits<T>::epsilon();
		};

		CUDA_DEVICE bool operator!=(const vec<2, T>& v) const {
			return !(*this == v);
		};

		CUDA_DEVICE vec<2, T>& operator=(const vec<2, T>& v) {
			this->x = v.x;
			this->y = v.y;
			return *this;
		}

		CUDA_DEVICE vec<2, T> operator+(const vec<2, T>& v) const {
			return vec2(this->x + v.x, this->y + v.y);
		};

		CUDA_DEVICE vec<2, T> operator-(const vec<2, T>& v) const {
			return vec2(this->x - v.x, this->y - v.y);
		};

		CUDA_DEVICE vec<2, T> operator*(const vec<2, T>& v) const {
			return vec2(this->x / v.x, this->y / v.y);
		};

		CUDA_DEVICE vec<2, T> operator/(const vec<2, T>& v) const {
			return vec2(this->x / v.x, this->y / v.y);
		};

		CUDA_DEVICE vec<2, T> operator-() const {
			return vec2(-this->x, -this->y);
		};

		CUDA_DEVICE vec<2, T> operator+(const T scalar) const {
			return vec2(this->x + scalar, this->y + scalar);
		};

		CUDA_DEVICE vec<2, T> operator-(const T scalar) const {
			return vec2(this->x - scalar, this->y - scalar);
		};

		CUDA_DEVICE vec<2, T> operator*(const T scalar) const {
			return vec2(this->x * scalar, this->y * scalar);
		};

		CUDA_DEVICE vec<2, T> operator/(const T scalar) const {
			return vec2(this->x / scalar, this->y / scalar);
		};
	};
}
