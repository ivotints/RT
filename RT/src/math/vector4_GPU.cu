#include <cmath>
#include "vector4.hpp"

__device__ void Vector4::add_cu(const Vector4& v, Vector4& r) const { r.x = x + v.x; r.y = y + v.y; r.z = z + v.z; r.w = w + v.w; }
__device__ void Vector4::sub_cu(const Vector4& v, Vector4& r) const { r.x = x - v.x; r.y = y - v.y; r.z = z - v.z; r.w = w - v.w; }
__device__ void Vector4::mul_cu(float scalar, Vector4& r) const { r.x = x * scalar; r.y = y * scalar; r.z = z * scalar; r.w = w * scalar; }
__device__ void Vector4::div_cu(float scalar, Vector4& r) const { r.x = x / scalar; r.y = y / scalar; r.z = z / scalar; r.w = w / scalar; }
__device__ float Vector4::dot_cu(const Vector4& v) const { return x * v.x + y * v.y + z * v.z + w * v.w; }

__device__ float Vector4::length_cu() const { return std::sqrt(dot_cu(*this)); }

__device__ void Vector4::normalize_cu(Vector4& r) const {
	float len = length_cu();
	if (len == 0) {
		r.x = 0.f;
		r.y = 0.f;
		r.z = 0.f;
		r.w = 0.f;
	} else {
		div_cu(len, r);
	}
}