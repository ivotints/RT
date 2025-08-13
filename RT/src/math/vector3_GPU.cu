#include <cmath>
#include "vector3.hpp"

__device__ void Vector3::add_cu(const Vector3& v, Vector3& r) const { r.x = x + v.x; r.y = y + v.y; r.z = z + v.z; }
__device__ void Vector3::sub_cu(const Vector3& v, Vector3& r) const { r.x = x - v.x; r.y = y - v.y; r.z = z - v.z; }
__device__ void Vector3::mul_cu(float scalar, Vector3& r) const { r.x = x * scalar; r.y = y * scalar; r.z = z * scalar; }
__device__ void Vector3::div_cu(float scalar, Vector3& r) const { r.x = x / scalar; r.y = y / scalar; r.z = z / scalar; }
__device__ float Vector3::dot_cu(const Vector3& v) const { return x * v.x + y * v.y + z * v.z; }
__device__ void Vector3::cross_cu(const Vector3& v, Vector3& r) const { r.x = y * v.z - z * v.y; r.y = z * v.x - x * v.z; r.z = x * v.y - y * v.x; }

__device__ float Vector3::length_cu() const { return std::sqrt(dot_cu(*this)); }

__device__ void Vector3::normalize_cu(Vector3& r) const {
	float len = length_cu();
	if (len == 0) {
		r.x = 0.f;
		r.y = 0.f;
		r.z = 0.f;
	} else {
		div_cu(len, r);
	}
}
