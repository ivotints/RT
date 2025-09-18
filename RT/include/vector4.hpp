#pragma once

#include <iostream>
#include <cmath>
#include "ANSI_color_codes.hpp"
#include "cuda_simd.hpp"
#include "vector3.hpp"
#include "vector2i_3i.hpp"

class alignas(16) Matrix4;

class alignas(16) Vector4 {
public:
	float x, y, z, w;

	CUDA_HOST CUDA_DEVICE inline Vector4() : x(0.f), y(0.f), z(0.f), w(0.f) {};
	CUDA_HOST CUDA_DEVICE inline Vector4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {};
	CUDA_HOST CUDA_DEVICE inline ~Vector4() {};

	void set(float, float, float, float = 1.f);
	Vector3 getVector3() const;

	#ifdef SSE4_1 // SSE4.1 version
		Vector4 add_sse4_1(const Vector4&) const;
		Vector4 sub_sse4_1(const Vector4&) const;
		Vector4 mul_sse4_1(float) const;
		Vector4 mul_sse4_1(const Matrix4&) const;
		Vector4 div_sse4_1(float) const;
		float dot_sse4_1(const Vector4&) const;
	#endif
	
	// clear C++ version
	Vector4 add_cpp(const Vector4&) const;
	Vector4 sub_cpp(const Vector4&) const;
	Vector4 mul_cpp(float) const;
	Vector4 mul_cpp(const Matrix4&) const;
	Vector4 div_cpp(float) const;
	float dot_cpp(const Vector4&) const;

	// Общие операторы, выбирающие реализацию
	Vector4 operator+(const Vector4&) const;
	Vector4 operator-(const Vector4&) const;
	Vector4 operator-() const;
	Vector4 operator*(float) const;
	Vector4 operator*(Matrix4) const;
	Vector4 operator/(float) const;
	float dot(const Vector4&) const;
	bool operator==(const Vector4&) const;
	bool operator!=(const Vector4&) const;

	float length() const;
	Vector4 normalize() const;
	Vector2i GetVector2i();

	friend std::ostream& operator<<(std::ostream&, const Vector4&);
	friend Vector4 operator*(float, const Vector4&);

	#ifdef __CUDACC__	// CUDA version
		CUDA_DEVICE Vector4 add_cu(const Vector4&) const;
		CUDA_DEVICE Vector4 sub_cu(const Vector4&) const;
		CUDA_DEVICE Vector4 mul_cu(float) const;
		CUDA_DEVICE Vector4 mul_cu(const Matrix4&) const;
		CUDA_DEVICE Vector4 div_cu(float) const;
		CUDA_DEVICE float dot_cu(const Vector4&) const;

		CUDA_DEVICE float length_cu() const;
		CUDA_DEVICE Vector4 normalize_cu() const;
	#endif
};
