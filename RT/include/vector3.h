#pragma once

#include <iostream>
#include <cmath>
#include "ANSI_color_codes.hpp"
#include "cuda.h"

#ifndef __CUDACC__
	#ifdef __SSE4_1__
		#include <smmintrin.h>
		#pragma message("SSE4.1 block enabled")
	#elif defined(__SSE__)
		#include <xmmintrin.h>
		#pragma message("SSE block enabled")
	#endif
#endif

class Vector3 {
public:
	float x, y, z;

	Vector3();
	Vector3(float, float, float);

	// SSE4.1 версии
	#ifdef __SSE4_1__
		Vector3 add_sse4(const Vector3&) const;
		Vector3 sub_sse4(const Vector3&) const;
		Vector3 mul_sse4(float) const;
		Vector3 div_sse4(float) const;
		float dot_sse4(const Vector3&) const;
		Vector3 cross_sse4(const Vector3&) const;
	#endif

	// SSE версии
	#ifdef __SSE__
		Vector3 add_sse(const Vector3&) const;
		Vector3 sub_sse(const Vector3&) const;
		Vector3 mul_sse(float) const;
		Vector3 div_sse(float) const;
		float dot_sse(const Vector3&) const;
		Vector3 cross_sse(const Vector3&) const;
	#endif

	// Чистый C++ вариант
	Vector3 add_cpp(const Vector3&) const;
	Vector3 sub_cpp(const Vector3&) const;
	Vector3 mul_cpp(float) const;
	Vector3 div_cpp(float) const;
	float dot_cpp(const Vector3&) const;
	Vector3 cross_cpp(const Vector3&) const;

	// Общие операторы, выбирающие реализацию
	float length() const;
	Vector3 normalize() const;
	Vector3 operator+(const Vector3&) const;
	Vector3 operator-(const Vector3&) const;
	Vector3 operator*(float) const;
	Vector3 operator/(float) const;
	float dot(const Vector3&) const;
	Vector3 cross(const Vector3&) const;
	friend std::ostream& operator<<(std::ostream& os, const Vector3& v);
	friend inline Vector3 operator*(float, const Vector3&);

	#ifdef __CUDACC__
		CUDA_DEVICE
		void add_cu(const Vector3&, Vector3&) const;
		CUDA_DEVICE
		void sub_cu(const Vector3&, Vector3&) const;
		CUDA_DEVICE
		void mul_cu(float, Vector3&) const;
		CUDA_DEVICE
		void div_cu(float, Vector3&) const;
		CUDA_DEVICE
		float dot_cu(const Vector3&) const;
		CUDA_DEVICE
		void cross_cu(const Vector3&, Vector3&) const;

		CUDA_DEVICE
		float length_cu() const;
		CUDA_DEVICE
		void normalize_cu(Vector3&) const;
	#endif
};
