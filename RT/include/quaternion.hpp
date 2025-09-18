#pragma once

#include "vector3.hpp"
#include "vector4.hpp"
#include "cuda_simd.hpp"

class alignas(16) Quaternion {
public:
	float w, x, y, z;

	CUDA_HOST CUDA_DEVICE inline Quaternion() : w(0.f), x(0.f), y(0.f), z(0.f) {};
	CUDA_HOST CUDA_DEVICE inline Quaternion(float _w, float _x, float _y, float _z) : w(_w), x(_x), y(_y), z(_z) {};
	CUDA_HOST CUDA_DEVICE inline ~Quaternion() {};
	CUDA_HOST CUDA_DEVICE inline void set(float _w, float _x, float _y, float _z) { w = _w; x = _x; y = _y; z = _z; };

	Quaternion fromAxisAngleRad(const Vector3&, float);
	Quaternion fromAxisAngleRad(const Vector4&, float);
	Quaternion fromAxisAngle(const Vector3&, float);
	Quaternion fromAxisAngle(const Vector4&, float);
	Quaternion normalize() const;
	Quaternion operator*(const Quaternion&) const;
	Quaternion operator/(float) const;
	Vector3 rotate(const Vector3&) const;
	Vector4 rotate(const Vector4&) const;
	#ifdef __CUDACC__	// CUDA version
		CUDA_DEVICE Quaternion mul_cu(const Quaternion&) const;
		CUDA_DEVICE Vector3 rotate_cu(const Vector3&) const;
		CUDA_DEVICE Vector4 rotate_cu(const Vector4&) const;
	#endif
};
