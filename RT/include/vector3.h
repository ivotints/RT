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
		Vector3 add_sse4(const Vector3& v) const;
		Vector3 sub_sse4(const Vector3& v) const;
		Vector3 mul_sse4(float scalar) const;
		Vector3 div_sse4(float scalar) const;
		float dot_sse4(const Vector3& v) const;
	#endif

	// SSE версии
	#ifdef __SSE__
		Vector3 add_sse(const Vector3& v) const;
		Vector3 sub_sse(const Vector3& v) const;
		Vector3 mul_sse(float scalar) const;
		Vector3 div_sse(float scalar) const;
		float dot_sse(const Vector3& v) const;
	#endif

    // Чистый C++ вариант
    Vector3 add_cpp(const Vector3& v) const;
    Vector3 sub_cpp(const Vector3& v) const;
    Vector3 mul_cpp(float scalar) const;
    Vector3 div_cpp(float scalar) const;
    float dot_cpp(const Vector3& v) const;

	// Общие операторы, выбирающие реализацию
    float length() const;
    Vector3 normalize() const;
    Vector3 operator+(const Vector3& v) const;
    Vector3 operator-(const Vector3& v) const;
    Vector3 operator*(float scalar) const;
    Vector3 operator/(float scalar) const;
    float dot(const Vector3& v) const;

	#ifdef __CUDACC__
    	CUDA_DEVICE
		void add_cu(const Vector3&, Vector3&) const;
    	CUDA_DEVICE
		void sub_cu(const Vector3&, Vector3&) const;
    	CUDA_DEVICE
		void mul_cu(float scalar, Vector3&) const;
    	CUDA_DEVICE
		void div_cu(float scalar, Vector3&) const;
    	CUDA_DEVICE
		float dot_cu(const Vector3&) const;

		CUDA_DEVICE
		float length_cu() const;
    	CUDA_DEVICE
		void normalize_cu(Vector3&) const;
    	// CUDA_DEVICE
		// Vector3 launch_add(const Vector3& v) const;
    	// CUDA_DEVICE
		// Vector3 launch_sub(const Vector3& v) const;
    	// CUDA_DEVICE
		// Vector3 launch_mul(float scalar) const;
    	// CUDA_DEVICE
		// Vector3 launch_dev(float scalar) const;
    	// CUDA_DEVICE
		// float launch_dot(const Vector3& v) const;
	#endif

	friend std::ostream& operator<<(std::ostream& os, const Vector3& v);
};
