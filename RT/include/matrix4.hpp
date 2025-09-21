#pragma once

#include <iostream>
#include <cstring>
#include "ANSI_color_codes.hpp"
#include "cuda_simd.hpp"
#include "vector4.hpp"

class alignas(16) Matrix4 {
public:
	float m4[16];

	CUDA_HOST CUDA_DEVICE inline Matrix4()  {
		std::memset(m4, 0, sizeof(m4));
	};

	CUDA_HOST CUDA_DEVICE inline Matrix4(float diag) {
		std::memset(m4, 0, sizeof(m4));
		m4[0] = m4[5] = m4[10] = m4[15] = diag;
	};

	CUDA_HOST CUDA_DEVICE inline ~Matrix4() {};

	void identity();

	#ifdef SSE4_1 // SSE4.1 version
		Matrix4 mul_sse4_1(const Matrix4&) const;
		Vector4 mul_sse4_1(const Vector4&) const;
	#endif

	// clear C++ version
	Matrix4 mul_cpp(const Matrix4&) const;
	Vector4 mul_cpp(const Vector4&) const;

	Matrix4 operator*(const Matrix4&) const;
	Vector4 operator*(const Vector4&) const;
	float& operator()(int, int);

	#ifdef __CUDACC__	// CUDA version
		CUDA_DEVICE Vector4 mul_cu(float) const;
		CUDA_DEVICE Vector4 mul_cu(const Vector4&) const;
	#endif

	friend std::ostream& operator<<(std::ostream& os, const Matrix4&);
};
