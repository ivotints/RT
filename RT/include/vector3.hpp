#pragma once

#include <iostream>
#include <cmath>
#include "ANSI_color_codes.hpp"
#include "cuda_simd.hpp"

class alignas(16) Vector4;

class alignas(16) Vector3 {
public:
	float x, y, z;

	CUDA_HOST CUDA_DEVICE inline Vector3() : x(0.f), y(0.f), z(0.f) {};
	CUDA_HOST CUDA_DEVICE inline Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {};
	CUDA_HOST CUDA_DEVICE inline ~Vector3() {};

	void set(float, float, float);
	Vector4 getVector4_Point();
	Vector4 getVector4_Direction();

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

	#ifdef __CUDACC__	// CUDA version
		CUDA_DEVICE Vector3 add_cu(const Vector3&) const;
		CUDA_DEVICE Vector3 sub_cu(const Vector3&) const;
		CUDA_DEVICE Vector3 mul_cu(float) const;
		CUDA_DEVICE Vector3 div_cu(float) const;
		CUDA_DEVICE float dot_cu(const Vector3&) const;
		CUDA_DEVICE Vector3 cross_cu(const Vector3&) const;

		CUDA_DEVICE float length_cu() const;
		CUDA_DEVICE Vector3 normalize_cu() const;
	#endif
};
