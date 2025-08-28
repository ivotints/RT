#pragma once

#include <iostream>
#include <cmath>
#include "ANSI_color_codes.hpp"
#include "cuda_simd.hpp"

class Vector3 {
public:
	float x, y, z;

	Vector3();
	Vector3(float, float, float);
	virtual ~Vector3();

	#ifdef SSE4_1 // SSE4.1 version
		Vector3 add_sse4_1(const Vector3&) const;
		Vector3 sub_sse4_1(const Vector3&) const;
		Vector3 mul_sse4_1(float) const;
		Vector3 div_sse4_1(float) const;
		float dot_sse4_1(const Vector3&) const;
		Vector3 cross_sse4_1(const Vector3&) const;
	
	#else // clear C++ version
		Vector3 add_cpp(const Vector3&) const;
		Vector3 sub_cpp(const Vector3&) const;
		Vector3 mul_cpp(float) const;
		Vector3 div_cpp(float) const;
		float dot_cpp(const Vector3&) const;
		Vector3 cross_cpp(const Vector3&) const;

	#endif

	// Общие операторы, выбирающие реализацию
	Vector3 operator+(const Vector3&) const;
	Vector3 operator-(const Vector3&) const;
	Vector3 operator*(float) const;
	Vector3 operator/(float) const;
	float dot(const Vector3&) const;
	Vector3 cross(const Vector3&) const;

	float length() const;
	Vector3 normalize() const;
	friend std::ostream& operator<<(std::ostream& os, const Vector3& v);
	friend Vector3 operator*(float, const Vector3&);

	#ifdef CUDACC
		CUDA_DEVICE void add_cu(const Vector3&, Vector3&) const;
		CUDA_DEVICE void sub_cu(const Vector3&, Vector3&) const;
		CUDA_DEVICE void mul_cu(float, Vector3&) const;
		CUDA_DEVICE void div_cu(float, Vector3&) const;
		CUDA_DEVICE float dot_cu(const Vector3&) const;
		CUDA_DEVICE void cross_cu(const Vector3&, Vector3&) const;

		CUDA_DEVICE float length_cu() const;
		CUDA_DEVICE void normalize_cu(Vector3&) const;
	#endif
};
