#include <cmath>
#include "vector4.hpp"

__device__ Vector4 Vector4::add_cu(const Vector4& v) const {
	return Vector4(x + v.x, y + v.y, z + v.z, w + v.w);
}

__device__ Vector4 Vector4::sub_cu(const Vector4& v) const {
	return Vector4(x - v.x, y - v.y, z - v.z, w - v.w);
}

__device__ Vector4 Vector4::mul_cu(float scalar) const {
	return Vector4(x * scalar, y * scalar, z * scalar, w * scalar);
}

__device__ Vector4 Vector4::div_cu(float scalar) const {
	return Vector4(x / scalar, y / scalar, z / scalar, w / scalar);
}

__device__ float Vector4::dot_cu(const Vector4& v) const { return x * v.x + y * v.y + z * v.z + w * v.w; }

__device__ float Vector4::length_cu() const { return std::sqrt(dot_cu(*this)); }

__device__ Vector4 Vector4::normalize_cu() const {
	float len = length_cu();
	if (len == 0.f) {
		return Vector4(0.f, 0.f, 0.f, 0.f);
	} else {
		return div_cu(len);
	}
}