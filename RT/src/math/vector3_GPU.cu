#include <cmath>
#include "vector3.hpp"

__device__ Vector3 Vector3::add_cu(const Vector3& v) const {
	return Vector3(x + v.x, y + v.y, z + v.z);
}

__device__ Vector3 Vector3::sub_cu(const Vector3& v) const {
	return Vector3(x - v.x, y - v.y, z - v.z);
}

__device__ Vector3 Vector3::mul_cu(float scalar) const {
	return Vector3(x * scalar, y * scalar, z * scalar);
}

__device__ Vector3 Vector3::div_cu(float scalar) const {
	return Vector3(x / scalar, y / scalar, z / scalar);
}

__device__ float Vector3::dot_cu(const Vector3& v) const {
	return x * v.x + y * v.y + z * v.z;
}

__device__ Vector3 Vector3::cross_cu(const Vector3& v) const {
	return Vector3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
}

__device__ float Vector3::length_cu() const { return std::sqrt(dot_cu(*this)); }

__device__ Vector3 Vector3::normalize_cu() const {
	float len = length_cu();
	if (len == 0.f) {
		return Vector3(0.f, 0.f, 0.f);
	} else {
		return div_cu(len);
	}
}
