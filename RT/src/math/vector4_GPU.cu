#include <cmath>
#include "vector4.hpp"
#include "matrix4.hpp"

__device__ Vector4 Vector4::add_cu(const Vector4& v) const {
	return Vector4(x + v.x, y + v.y, z + v.z, w + v.w);
}

__device__ Vector4 Vector4::sub_cu(const Vector4& v) const {
	return Vector4(x - v.x, y - v.y, z - v.z, w - v.w);
}

__device__ Vector4 Vector4::mul_cu(float scalar) const {
	return Vector4(x * scalar, y * scalar, z * scalar, w * scalar);
}

__device__ Vector4 Vector4::mul_cu(const Matrix4& m) const {
	Vector4 result;

	result.x = this->x * m.m4[0] + this->y * m.m4[4] + this->z * m.m4[ 8] + this->w * m.m4[12];
	result.y = this->x * m.m4[1] + this->y * m.m4[5] + this->z * m.m4[ 9] + this->w * m.m4[13];
	result.z = this->x * m.m4[2] + this->y * m.m4[6] + this->z * m.m4[10] + this->w * m.m4[14];
	result.w = this->x * m.m4[3] + this->y * m.m4[7] + this->z * m.m4[11] + this->w * m.m4[15];

	return result;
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