#pragma once

#include <iostream>
#include <cstring>
#include "ANSI_color_codes.hpp"
#include "cuda_simd.hpp"
#include "vector3.hpp"

class alignas(16) Matrix3 {
public:
	float m3[9];

	CUDA_HOST CUDA_DEVICE inline Matrix3()  {
		std::memset(m3, 0, sizeof(m3));
	};

	CUDA_HOST CUDA_DEVICE inline Matrix3(float diag) {
		std::memset(m3, 0, sizeof(m3));
		m3[0] = m3[3] = m3[8] = diag;
	};

	CUDA_HOST CUDA_DEVICE inline ~Matrix3() {};

	void identity();

	#ifdef SSE4_1 // SSE4.1 version
		Matrix3 m3_mul_sse4_1(const Matrix3&) const;
		Vector3 v3_mul_sse4_1(const Vector3&, const float = 1.f) const;
	#endif
	// clear C++ version
	Matrix3 m3_mul_cpp(const Matrix3&) const;
	Vector3 v3_mul_cpp(const Vector3&) const;

	Matrix3 operator*(const Matrix3&) const;
	Vector3 operator*(const Vector3&) const;
	float& operator()(int, int);

	friend std::ostream& operator<<(std::ostream& os, const Matrix3&);
};
