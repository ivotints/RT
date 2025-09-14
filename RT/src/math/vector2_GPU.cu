#include <cmath>
#include "vector2.hpp"

__device__ Vector2 Vector2::add_cu(const Vector2& v) const {
	return Vector2(x + v.x, y + v.y);
}

__device__ Vector2 Vector2::sub_cu(const Vector2& v) const {
	return Vector2(x - v.x, y - v.y);
}

__device__ Vector2 Vector2::mul_cu(float scalar) const {
	return Vector2(x * scalar, y * scalar);
}

__device__ Vector2 Vector2::div_cu(float scalar) const {
	return Vector2(x / scalar, y / scalar);
}

__device__ float Vector2::dot_cu(const Vector2& v) const {
	return x * v.x + y * v.y;
}

__device__ float Vector2::length_cu() const { return std::sqrt(dot_cu(*this)); }

__device__ Vector2 Vector2::normalize_cu() const {
	float len = length_cu();
	if (len == 0.f) {
		return Vector2(0.f, 0.f);
	} else {
		return div_cu(len);
	}
}
