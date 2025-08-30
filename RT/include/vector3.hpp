#pragma once

#include <iostream>
#include <cmath>
#include "ANSI_color_codes.hpp"
#include "cuda_simd.hpp"

class Vector3 {
public:
	alignas(16) float x, y, z;

	inline CUDA_HOST CUDA_DEVICE Vector3() : x(0.f), y(0.f), z(0.f) {};
	inline CUDA_HOST CUDA_DEVICE Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {};
	inline CUDA_HOST CUDA_DEVICE virtual ~Vector3() {};

	#ifdef SSE4_1 // SSE4.1 version
		Vector3 add_sse4_1(const Vector3&) const;
		Vector3 sub_sse4_1(const Vector3&) const;
		Vector3 mul_sse4_1(float) const;
		Vector3 div_sse4_1(float) const;
		float dot_sse4_1(const Vector3&) const;
		Vector3 cross_sse4_1(const Vector3&) const;
	#endif	
	
	// clear C++ version
	Vector3 add_cpp(const Vector3&) const;
	Vector3 sub_cpp(const Vector3&) const;
	Vector3 mul_cpp(float) const;
	Vector3 div_cpp(float) const;
	float dot_cpp(const Vector3&) const;
	Vector3 cross_cpp(const Vector3&) const;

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
