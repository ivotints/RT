#pragma once

#include <iostream>
#include <cmath>
#include "ANSI_color_codes.hpp"
#include "cuda_simd.hpp"

class Vector4 {
public:
	alignas(16) float x, y, z, w;

	inline CUDA_HOST CUDA_DEVICE Vector4() : x(0.f), y(0.f), z(0.f), w(0.f) {};
	inline CUDA_HOST CUDA_DEVICE Vector4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {};
	inline CUDA_HOST CUDA_DEVICE virtual ~Vector4() {};

	#ifdef SSE4_1 // SSE4.1 version
		Vector4 add_sse4_1(const Vector4&) const;
		Vector4 sub_sse4_1(const Vector4&) const;
		Vector4 mul_sse4_1(float) const;
		Vector4 div_sse4_1(float) const;
		float dot_sse4_1(const Vector4&) const;
	#endif
	
	// clear C++ version
	Vector4 add_cpp(const Vector4&) const;
	Vector4 sub_cpp(const Vector4&) const;
	Vector4 mul_cpp(float) const;
	Vector4 div_cpp(float) const;
	float dot_cpp(const Vector4&) const;

	// Общие операторы, выбирающие реализацию
	Vector4 operator+(const Vector4&) const;
	Vector4 operator-(const Vector4&) const;
	Vector4 operator*(float) const;
	Vector4 operator/(float) const;
	float dot(const Vector4&) const;

	float length() const;
	Vector4 normalize() const;
	friend std::ostream& operator<<(std::ostream&, const Vector4&);
	friend Vector4 operator*(float, const Vector4&);

	#ifdef CUDACC
		CUDA_DEVICE void add_cu(const Vector4&, Vector4&) const;
		CUDA_DEVICE void sub_cu(const Vector4&, Vector4&) const;
		CUDA_DEVICE void mul_cu(float, Vector4&) const;
		CUDA_DEVICE void div_cu(float, Vector4&) const;
		CUDA_DEVICE float dot_cu(const Vector4&) const;

		CUDA_DEVICE float length_cu() const;
		CUDA_DEVICE void normalize_cu(Vector4&) const;
	#endif
};
