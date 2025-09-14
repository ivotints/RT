#pragma once

#include <iostream>
#include <cmath>
#include "ANSI_color_codes.hpp"
#include "cuda_simd.hpp"

class alignas(16) Vector2 {
public:
	float x, y;

	CUDA_HOST CUDA_DEVICE inline Vector2() : x(0.f), y(0.f) {};
	CUDA_HOST CUDA_DEVICE inline Vector2(float _x, float _y) : x(_x), y(_y) {};
	CUDA_HOST CUDA_DEVICE inline ~Vector2() {};

	void set(float, float);

	#ifdef SSE4_1 // SSE4.1 version
		Vector2 add_sse4_1(const Vector2&) const;
		Vector2 sub_sse4_1(const Vector2&) const;
		Vector2 mul_sse4_1(float) const;
		Vector2 div_sse4_1(float) const;
		float dot_sse4_1(const Vector2&) const;
	#endif	
	
	// clear C++ version
	Vector2 add_cpp(const Vector2&) const;
	Vector2 sub_cpp(const Vector2&) const;
	Vector2 mul_cpp(float) const;
	Vector2 div_cpp(float) const;
	float dot_cpp(const Vector2&) const;
	Vector2 cross_cpp(const Vector2&) const;

	// Общие операторы, выбирающие реализацию
	Vector2 operator+(const Vector2&) const;
	Vector2 operator-(const Vector2&) const;
	Vector2 operator*(float) const;
	Vector2 operator/(float) const;
	float dot(const Vector2&) const;
	Vector2 cross(const Vector2&) const;

	float length() const;
	Vector2 normalize() const;
	friend std::ostream& operator<<(std::ostream& os, const Vector2& v);
	friend Vector2 operator*(float, const Vector2&);

	#ifdef CUDACC	// CUDA version
		CUDA_DEVICE Vector2 add_cu(const Vector2&) const;
		CUDA_DEVICE Vector2 sub_cu(const Vector2&) const;
		CUDA_DEVICE Vector2 mul_cu(float) const;
		CUDA_DEVICE Vector2 div_cu(float) const;
		CUDA_DEVICE float dot_cu(const Vector2&) const;
		CUDA_DEVICE Vector2 cross_cu(const Vector2&) const;

		CUDA_DEVICE float length_cu() const;
		CUDA_DEVICE Vector2 normalize_cu() const;
	#endif
};
