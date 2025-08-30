#pragma once

#include <iostream>
#include <cstring>
#include "ANSI_color_codes.hpp"
#include "cuda_simd.hpp"
#include "vector3.hpp"
#include "vector4.hpp"

class Matrix4 {
public:
	alignas(16) float m4[16];

	inline CUDA_HOST CUDA_DEVICE Matrix4()  {
		std::memset(m4, 0, sizeof(m4));
	};

	inline CUDA_HOST CUDA_DEVICE Matrix4(float diag) {
		std::memset(m4, 0, sizeof(m4));
		m4[0] = m4[5] = m4[10] = m4[15] = diag;
	};

	inline CUDA_HOST CUDA_DEVICE virtual ~Matrix4() {};

	void identity();

	#ifdef SSE4_1 // SSE4.1 version
		Matrix4 m4_mul_sse4_1(const Matrix4&) const;
		Vector4 v4_mul_sse4_1(const Vector4&) const;
		Vector3 v3_mul_sse4_1(const Vector3&, const float = 1.f) const;
	#endif
	// clear C++ version
	Matrix4 m4_mul_cpp(const Matrix4&) const;
	Vector4 v4_mul_cpp(const Vector4&) const;
	Vector3 v3_mul_cpp(const Vector3&, const float = 1.f) const;

	Matrix4 operator*(const Matrix4&) const;
	Vector4 operator*(const Vector4&) const;
	Vector3 operator*(const Vector3&) const;
	float& operator()(int, int);

	friend std::ostream& operator<<(std::ostream& os, const Matrix4&);
};
