#pragma once

#include "GLSL/types.hpp"

namespace glsl {
	template<typename T>
	struct vec<3, T> {
		union {
			struct { T x, y, z; };
			struct { T r, g, b; };
			struct { T s, t, p; };
			T data[3];
    	};

		CUDA_HOST CUDA_DEVICE static constexpr int length(){return 3;};

		CUDA_HOST CUDA_DEVICE vec()
			: x(0), y(0), z(0)
		{};

		CUDA_HOST CUDA_DEVICE vec(T _x, T _y, T _z)
			: x(_x), y(_y), z(_z)
		{}

		CUDA_HOST CUDA_DEVICE vec(const vec<3, T>& v)
			: x(v.x), y(v.y), z(v.z)
		{};

		CUDA_HOST CUDA_DEVICE vec(const T scalar)
			: x(scalar), y(scalar), z(scalar)
		{};

		CUDA_HOST CUDA_DEVICE vec(const vec<4, T>& v)
			: x(v.x), y(v.y), z(v.z)
		{};

		CUDA_HOST CUDA_DEVICE vec(const vec<2, T>& v, const T _z)
			: x(v.x), y(v.y), z(_z)
		{};

		CUDA_HOST CUDA_DEVICE vec(const T _x, const vec<2, T>& v)
			: x(_x), y(v.x), z(v.y)
		{};

		CUDA_HOST CUDA_DEVICE inline T & operator[](int i) {
			switch(i) {
			default:
			case 0:
				return this->x;
			case 1:
				return this->y;
			case 2:
				return this->z;
			};
		};

		CUDA_HOST CUDA_DEVICE inline T const& operator[](int i) const {
			switch(i) {
			default:
			case 0:
				return this->x;
			case 1:
				return this->y;
			case 2:
				return this->z;
			};
		};

		CUDA_HOST CUDA_DEVICE bool operator==(const vec<3, T>& v) const {
			return std::fabs(this->x - v.x) < std::numeric_limits<T>::epsilon() &&
			std::fabs(this->y - v.y) < std::numeric_limits<T>::epsilon()  &&
			std::fabs(this->z - v.z) < std::numeric_limits<T>::epsilon();
		};

		CUDA_HOST CUDA_DEVICE bool operator!=(const vec<3, T>& v) const {
			return !(*this == v);
		};

		CUDA_HOST CUDA_DEVICE vec<3, T>& operator=(const vec<3, T>& v) {
			this->x = v.x;
			this->y = v.y;
			this->z = v.z;
			return *this;
		}

		CUDA_HOST CUDA_DEVICE vec<3, T> operator+(const vec<3, T>& v) const {
			return vec3(this->x + v.x, this->y + v.y, this->z + v.z);
		};

		CUDA_HOST CUDA_DEVICE vec<3, T> operator-(const vec<3, T>& v) const {
			return vec3(this->x - v.x, this->y - v.y, this->z - v.z);
		};

		CUDA_HOST CUDA_DEVICE vec<3, T> operator*(const vec<3, T>& v) const {
			return vec3(this->x / v.x, this->y / v.y, this->z / v.z);
		};

		CUDA_HOST CUDA_DEVICE vec<3, T> operator/(const vec<3, T>& v) const {
			return vec3(this->x / v.x, this->y / v.y, this->z / v.z);
		};

		CUDA_HOST CUDA_DEVICE vec<3, T> operator-() const {
			return vec3(-this->x, -this->y, -this->z);
		};

		CUDA_HOST CUDA_DEVICE vec<3, T> operator+(const T scalar) const {
			return vec3(this->x + scalar, this->y + scalar, this->z + scalar);
		};

		CUDA_HOST CUDA_DEVICE vec<3, T> operator-(const T scalar) const {
			return vec3(this->x - scalar, this->y - scalar, this->z - scalar);
		};

		CUDA_HOST CUDA_DEVICE vec<3, T> operator*(const T scalar) const {
			return vec3(this->x * scalar, this->y * scalar, this->z * scalar);
		};

		CUDA_HOST CUDA_DEVICE vec<3, T> operator/(const T scalar) const {
			return vec3(this->x / scalar, this->y / scalar, this->z / scalar);
		};
	};
}
