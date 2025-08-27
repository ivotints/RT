#pragma once

#include <iostream>
#include "ANSI_color_codes.hpp"
#include "cuda_simd.hpp"
#include "vector3.hpp"
#include "vector4.hpp"

class Matrix4 {
public:
	float m4[16];

	Matrix4();
	virtual ~Matrix4();

	void identity();

	#ifdef SSE4_1 // SSE4.1 version
		Matrix4 m4_mul_sse4_1(const Matrix4&) const;
		Vector4 v4_mul_sse4_1(const Vector4&) const;
		Vector3 v3_mul_sse4_1(const Vector3&, const float = 1.f) const;
	// #elif defined(AVX2) // AVX2 version
	// 	Matrix4 m4_mul_avx2(const Matrix4&) const;
	// 	Vector4 v4_mul_avx2(const Vector4&) const;
	// 	Vector3 v3_mul_avx2(const Vector3&, const float = 1.f) const;
	#else // clear C++ version
		Matrix4 m4_mul_cpp(const Matrix4&) const;
		Vector4 v4_mul_cpp(const Vector4&) const;
		Vector3 v3_mul_cpp(const Vector3&, const float = 1.f) const;
	#endif

	Matrix4 operator*(const Matrix4& other) const;
};
