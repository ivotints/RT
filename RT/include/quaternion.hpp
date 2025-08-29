#pragma once

#include "vector3.hpp"
#include "cuda_simd.hpp"

class Quaternion {
public:
	alignas(16) float w, x, y, z;

	CUDA_DEVICE CUDA_HOST Quaternion();
	CUDA_DEVICE CUDA_HOST Quaternion(float, float, float, float);
	virtual ~Quaternion();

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
