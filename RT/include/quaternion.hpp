#pragma once

#include "vector3.hpp"
#include "cuda_simd.hpp"

class Quaternion {
public:
	alignas(16) float w, x, y, z;

	inline CUDA_HOST CUDA_DEVICE Quaternion() : w(0.f), x(0.f), y(0.f), z(0.f) {};
	inline CUDA_HOST CUDA_DEVICE Quaternion(float _w, float _x, float _y, float _z) : w(_w), x(_x), y(_y), z(_z) {};
	inline CUDA_HOST CUDA_DEVICE virtual ~Quaternion() {};

	static Quaternion fromAxisAngle(const Vector3&, float);
	Quaternion normalize() const;
	Quaternion operator*(const Quaternion&) const;
	Quaternion operator/(float) const;
	Vector3 rotate(const Vector3&) const;
	#ifdef CUDACC
		CUDA_DEVICE void set_cu(float w, float x, float y, float z);
		CUDA_DEVICE Quaternion mul_cu(const Quaternion&) const;
		CUDA_DEVICE Vector3 rotate_cu(const Vector3&) const;
	#endif
};
