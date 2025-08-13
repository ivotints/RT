#include <iostream>
#include <cmath>
#include "ANSI_color_codes.hpp"
#include "cuda.h"

#ifdef __CUDACC__
	#pragma message("CUDA block enabled")
#else
	#ifdef __SSE4_1__
		#include <smmintrin.h>
		#pragma message("SSE4.1 block enabled")
	#elif defined(__SSE__)
		#include <xmmintrin.h>
		#pragma message("SSE block enabled")
	#endif
#endif

class Vector4 {
public:
	float x, y, z, w;

	Vector4();
	Vector4(float, float, float, float);

	// SSE4.1 версии
	#ifdef __SSE4_1__
		Vector4 add_sse4(const Vector4&) const;
		Vector4 sub_sse4(const Vector4&) const;
		Vector4 mul_sse4(float) const;
		Vector4 div_sse4(float) const;
		float dot_sse4(const Vector4&) const;
		// Vector4 cross_sse4(const Vector4&) const;
	#endif

	// SSE версии
	#ifdef __SSE__
		Vector4 add_sse(const Vector4&) const;
		Vector4 sub_sse(const Vector4&) const;
		Vector4 mul_sse(float) const;
		Vector4 div_sse(float) const;
		float dot_sse(const Vector4&) const;
		// Vector4 cross_sse(const Vector4&) const;
	#endif

	// Чистый C++ вариант
	Vector4 add_cpp(const Vector4&) const;
	Vector4 sub_cpp(const Vector4&) const;
	Vector4 mul_cpp(float) const;
	Vector4 div_cpp(float) const;
	float dot_cpp(const Vector4&) const;
	// Vector4 cross_cpp(const Vector4&) const;

	float length() const;
	Vector4 normalize() const;

	// Общие операторы, выбирающие реализацию
	Vector4 operator+(const Vector4&) const;
	Vector4 operator-(const Vector4&) const;
	Vector4 operator*(float) const;
	Vector4 operator/(float) const;
	float dot(const Vector4&) const;
	// Vector4 cross(const Vector4&) const;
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
		// CUDA_DEVICE
		// void cross_cu(const Vector3&, Vector3&) const;

		CUDA_DEVICE
		float length_cu() const;
		CUDA_DEVICE
		void normalize_cu(Vector4&) const;
	#endif
};
