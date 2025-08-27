#pragma once

#include <iostream>
#include <cmath>
#include "ANSI_color_codes.hpp"
#include "cuda_simd.hpp"

class Vector4 {
public:
	float x, y, z, w;

	Vector4();
	Vector4(float, float, float, float);
	virtual ~Vector4();

	#ifdef SSE4_1 // SSE4.1 version
		Vector4 add_sse4_1(const Vector4&) const;
		Vector4 sub_sse4_1(const Vector4&) const;
		Vector4 mul_sse4_1(float) const;
		Vector4 div_sse4_1(float) const;
		float dot_sse4_1(const Vector4&) const;
	// #elif defined(AVX2) // AVX2 version
	// 	Vector4 add_avx2(const Vector4&) const;
	// 	Vector4 sub_avx2(const Vector4&) const;
	// 	Vector4 mul_avx2(float) const;
	// 	Vector4 div_avx2(float) const;
	// 	float dot_avx2(const Vector4&) const;
	#else // clear C++ version
		Vector4 add_cpp(const Vector4&) const;
		Vector4 sub_cpp(const Vector4&) const;
		Vector4 mul_cpp(float) const;
		Vector4 div_cpp(float) const;
		float dot_cpp(const Vector4&) const;
	#endif

	// Общие операторы, выбирающие реализацию
	Vector4 operator+(const Vector4&) const;
	Vector4 operator-(const Vector4&) const;
	Vector4 operator*(float) const;
	Vector4 operator/(float) const;
	float dot(const Vector4&) const;

	float length() const;
	Vector4 normalize() const;
	friend std::ostream& operator<<(std::ostream&, const Vector4&);
	friend inline Vector4 operator*(float, const Vector4&);

	#ifdef __CUDACC__
		CUDA_DEVICE
		void add_cu(const Vector4&, Vector4&) const;
		CUDA_DEVICE
		void sub_cu(const Vector4&, Vector4&) const;
		CUDA_DEVICE
		void mul_cu(float, Vector4&) const;
		CUDA_DEVICE
		void div_cu(float, Vector4&) const;
		CUDA_DEVICE
		float dot_cu(const Vector4&) const;

		CUDA_DEVICE
		float length_cu() const;
		CUDA_DEVICE
		void normalize_cu(Vector4&) const;
	#endif
};
