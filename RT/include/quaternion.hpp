#pragma once

#include "vector3.hpp"
#include "cuda_simd.hpp"

class Quaternion {
public:
	alignas(16) float w, x, y, z;

	CUDA_HOST CUDA_DEVICE inline Quaternion() : w(0.f), x(0.f), y(0.f), z(0.f) {};
	CUDA_HOST CUDA_DEVICE inline Quaternion(float _w, float _x, float _y, float _z) : w(_w), x(_x), y(_y), z(_z) {};
	CUDA_HOST CUDA_DEVICE inline virtual ~Quaternion() {};
	CUDA_HOST CUDA_DEVICE inline void set(float _w, float _x, float _y, float _z) { w = _w; x = _x; y = _y; z = _z; };

	static Quaternion fromAxisAngle(const Vector3&, float);
	Quaternion normalize() const;
	Quaternion operator*(const Quaternion&) const;
	Quaternion operator/(float) const;
	Vector3 rotate(const Vector3&) const;
	#ifdef CUDACC
		CUDA_DEVICE Quaternion mul_cu(const Quaternion&) const;
		CUDA_DEVICE Vector3 rotate_cu(const Vector3&) const;
	#endif
};
