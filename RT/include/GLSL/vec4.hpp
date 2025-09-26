#pragma once

/*
{ x, y, z, w } Useful when accessing vectors that represent points or normals
{ r, g, b, a } Useful when accessing vectors that represent colors
{ s, t, p, q } Useful when accessing vectors that represent texture coordinates
*/

#include "GLSL/types.hpp"

#pragma message "Compiling GLSL for " GRNB STR(_TYPENAME) RESET " type"

namespace glsl {
	template<typename T>
	struct alignas(16) vec<4, T> {
		union {
			struct { T x, y, z, w; };
			struct { T r, g, b, a; };
			struct { T s, t, p, q; };
			T data[4];
		};

		CUDA_DEVICE static constexpr int length(){return 4;};

		CUDA_DEVICE vec()
			: x(0), y(0), z(0), w(0)
		{};

		CUDA_DEVICE vec(T _x, T _y, T _z, T _w)
			: x(_x), y(_y), z(_z), w(_w)
		{}

		CUDA_DEVICE vec(const vec<4, T>& v)
			: x(v.x), y(v.y), z(v.z), w(v.w)
		{};

		CUDA_DEVICE vec(T scalar)
			: x(scalar), y(scalar), z(scalar), w(scalar)
		{};

		CUDA_DEVICE vec(const vec<3, T>& v, T _w)
			: x(v.x), y(v.y), z(v.z), w(_w)
		{};

		CUDA_DEVICE vec(T _x, const vec<3, T>& v)
			: x(_x), y(v.x), z(v.y), w(v.z)
		{};

		CUDA_DEVICE vec(const vec<2, T>& v, T _z, T _w)
			: x(v.x), y(v.y), z(_z), w(_w)
		{};

		CUDA_DEVICE vec(T _x, T _y, const vec<2, T>& v)
			: x(_x), y(_y), z(v.x), w(v.y)
		{};

		CUDA_DEVICE inline T & operator[](int i) {
			switch(i) {
			case 0:
			case 1:
			case 2:
			case 3:
				return this->data[i];
			default:
				return this->data[0];
			};
		};

		CUDA_DEVICE inline T const& operator[](int i) const {
			switch(i) {
			case 0:
			case 1:
			case 2:
			case 3:
				return this->data[i];
			default:
				return this->data[0];
			};
		};

		CUDA_DEVICE bool operator==(const vec<4, T>& v) const {
			vec<4, T> result = *this - v;
			return std::fabs(result.x) < std::numeric_limits<T>::epsilon() &&
			std::fabs(result.y) < std::numeric_limits<T>::epsilon()  &&
			std::fabs(result.z) < std::numeric_limits<T>::epsilon() &&
			std::fabs(result.w) < std::numeric_limits<T>::epsilon();
		};

		CUDA_DEVICE bool operator!=(const vec<4, T>& v) const {
			return !(*this == v);
		};

		CUDA_DEVICE vec<4, T>& operator=(const vec<4, T>& v) {
			this->x = v.x;
			this->y = v.y;
			this->z = v.z;
			this->w = v.w;
			return *this;
		}

		CUDA_DEVICE vec<4, T> operator+(const vec<4, T>& v) const {
			#ifdef SSE4_1
				alignas(16) T out[4];
				#if MATH_TYPENAME == FLOAT
					__m128 _a = _mm_load_ps(this->data);
					__m128 _b = _mm_load_ps(v.data);
					__m128 _r = _mm_add_ps(_a, _b);
					_mm_store_ps(out, _r);
				#elif MATH_TYPENAME == DOUBLE
					__m128d _a1 = _mm_load_pd(this->data);
					__m128d _a2 = _mm_load_pd(&this->data[2]);
					__m128d _b1 = _mm_load_pd(v.data);
					__m128d _b2 = _mm_load_pd(&v.data[2]);
					__m128d _r1 = _mm_add_pd(_a1, _b1);
					__m128d _r2 = _mm_add_pd(_a2, _b2);
					_mm_store_pd(out, _r1);
					_mm_store_pd(&out[2], _r2);
				#endif
				return vec4(out[0], out[1], out[2], out[3]);
			#else
				return vec4(this->x + v.x, this->y + v.y, this->z + v.z, this->w + v.w);
			#endif
		};

		CUDA_DEVICE vec<4, T> operator-(const vec<4, T>& v) const {
			#ifdef SSE4_1
				alignas(16) T out[4];
				#if MATH_TYPENAME == FLOAT
					__m128 _a = _mm_load_ps(this->data);
					__m128 _b = _mm_load_ps(v.data);
					__m128 _r = _mm_sub_ps(_a, _b);
					_mm_store_ps(out, _r);
				#elif MATH_TYPENAME == DOUBLE
					__m128d _a1 = _mm_load_pd(this->data);
					__m128d _a2 = _mm_load_pd(&this->data[2]);
					__m128d _b1 = _mm_load_pd(v.data);
					__m128d _b2 = _mm_load_pd(&v.data[2]);
					__m128d _r1 = _mm_sub_pd(_a1, _b1);
					__m128d _r2 = _mm_sub_pd(_a2, _b2);
					_mm_store_pd(out, _r1);
					_mm_store_pd(&out[2], _r2);
				#endif
				return vec4(out[0], out[1], out[2], out[3]);
			#else
				return vec4(this->x - v.x, this->y - v.y, this->z - v.z, this->w - v.w);
			#endif
		};

		CUDA_DEVICE vec<4, T> operator*(const vec<4, T>& v) const {
			#ifdef SSE4_1
				alignas(16) T out[4];
				#if MATH_TYPENAME == FLOAT
					__m128 _a = _mm_load_ps(this->data);
					__m128 _b = _mm_load_ps(v.data);
					__m128 _r = _mm_mul_ps(_a, _b);
					_mm_store_ps(out, _r);
				#elif MATH_TYPENAME == DOUBLE
					__m128d _a1 = _mm_load_pd(this->data);
					__m128d _a2 = _mm_load_pd(&this->data[2]);
					__m128d _b1 = _mm_load_pd(v.data);
					__m128d _b2 = _mm_load_pd(&v.data[2]);
					__m128d _r1 = _mm_mul_pd(_a1, _b1);
					__m128d _r2 = _mm_mul_pd(_a2, _b2);
					_mm_store_pd(out, _r1);
					_mm_store_pd(&out[2], _r2);
				#endif
				return vec4(out[0], out[1], out[2], out[3]);
			#else
				return vec4(this->x * v.x, this->y * v.y, this->z * v.z, this->w * v.w);
			#endif
		};

		CUDA_DEVICE vec<4, T> operator/(const vec<4, T>& v) const {
			#ifdef SSE4_1
				alignas(16) T out[4];
				#if MATH_TYPENAME == FLOAT
					__m128 _a = _mm_load_ps(this->data);
					__m128 _b = _mm_load_ps(v.data);
					__m128 _r = _mm_div_ps(_a, _b);
					_mm_store_ps(out, _r);
				#elif MATH_TYPENAME == DOUBLE
					__m128d _a1 = _mm_load_pd(this->data);
					__m128d _a2 = _mm_load_pd(&this->data[2]);
					__m128d _b1 = _mm_load_pd(v.data);
					__m128d _b2 = _mm_load_pd(&v.data[2]);
					__m128d _r1 = _mm_div_pd(_a1, _b1);
					__m128d _r2 = _mm_div_pd(_a2, _b2);
					_mm_store_pd(out, _r1);
					_mm_store_pd(&out[2], _r2);
				#endif
				return vec4(out[0], out[1], out[2], out[3]);
			#else
				return vec4(this->x / v.x, this->y / v.y, this->z / v.z, this->w / v.w);
			#endif
		};

		CUDA_DEVICE vec<4, T> operator-() const {
			return vec4(-this->x, -this->y, -this->z, -this->w);
		};

		CUDA_DEVICE vec<4, T> operator+(T scalar) const {
			#ifdef SSE4_1
				alignas(16) T out[4];
				#if MATH_TYPENAME == FLOAT
					#pragma message("debug FLOAT")
					__m128 _a = _mm_load_ps(this->data);
					__m128 _b = _mm_set1_ps(scalar);
					__m128 _r = _mm_add_ps(_a, _b);
					_mm_store_ps(out, _r);
				#elif MATH_TYPENAME == DOUBLE
					__m128d _a1 = _mm_load_pd(this->data);
					__m128d _a2 = _mm_load_pd(&this->data[2]);
					__m128d _b = _mm_set1_pd(scalar);
					__m128d _r1 = _mm_add_pd(_a1, _b);
					__m128d _r2 = _mm_add_pd(_a2, _b);
					_mm_store_pd(out, _r1);
					_mm_store_pd(&out[2], _r2);
				#endif
				return vec4(out[0], out[1], out[2], out[3]);
			#else
				return vec4(this->x + scalar, this->y + scalar, this->z + scalar, this->w + scalar);
			#endif
		};

		CUDA_DEVICE vec<4, T> operator-(T scalar) const {
			#ifdef SSE4_1
				alignas(16) T out[4];
				#if MATH_TYPENAME == FLOAT
					__m128 _a = _mm_load_ps(this->data);
					__m128 _b = _mm_set1_ps(scalar);
					__m128 _r = _mm_sub_ps(_a, _b);
					_mm_store_ps(out, _r);
				#elif MATH_TYPENAME == DOUBLE
					__m128d _a1 = _mm_load_pd(this->data);
					__m128d _a2 = _mm_load_pd(&this->data[2]);
					__m128d _b = _mm_set1_pd(scalar);
					__m128d _r1 = _mm_sub_pd(_a1, _b);
					__m128d _r2 = _mm_sub_pd(_a2, _b);
					_mm_store_pd(out, _r1);
					_mm_store_pd(&out[2], _r2);
				#endif
				return vec4(out[0], out[1], out[2], out[3]);
			#else
				return vec4(this->x - scalar, this->y - scalar, this->z - scalar, this->w - scalar);
			#endif
		};

		CUDA_DEVICE vec<4, T> operator*(T scalar) const {
			#ifdef SSE4_1
				alignas(16) T out[4];
				#if MATH_TYPENAME == FLOAT
					__m128 _a = _mm_load_ps(this->data);
					__m128 _b = _mm_set1_ps(scalar);
					__m128 _r = _mm_mul_ps(_a, _b);
					_mm_store_ps(out, _r);
					return vec4(out[0], out[1], out[2], out[3]);
				#elif MATH_TYPENAME == DOUBLE
					__m128d _a1 = _mm_load_pd(this->data);
					__m128d _a2 = _mm_load_pd(&this->data[2]);
					__m128d _b = _mm_set1_pd(scalar);
					__m128d _r1 = _mm_mul_pd(_a1, _b);
					__m128d _r2 = _mm_mul_pd(_a2, _b);
					_mm_store_pd(out, _r1);
					_mm_store_pd(&out[2], _r2);
				#endif
				return vec4(out[0], out[1], out[2], out[3]);
			#else
				return vec4(this->x * scalar, this->y * scalar, this->z * scalar, this->w * scalar);
			#endif
		};

		CUDA_DEVICE vec<4, T> operator/(T scalar) const {
			#ifdef SSE4_1
				alignas(16) T out[4];
				#if MATH_TYPENAME == FLOAT
					__m128 _a = _mm_load_ps(this->data);
					__m128 _b = _mm_set1_ps(scalar);
					__m128 _r = _mm_div_ps(_a, _b);
					_mm_store_ps(out, _r);
				#elif MATH_TYPENAME == DOUBLE
					__m128d _a1 = _mm_load_pd(this->data);
					__m128d _a2 = _mm_load_pd(&this->data[2]);
					__m128d _b = _mm_set1_pd(scalar);
					__m128d _r1 = _mm_div_pd(_a1, _b);
					__m128d _r2 = _mm_div_pd(_a2, _b);
					_mm_store_pd(out, _r1);
					_mm_store_pd(&out[2], _r2);
				#endif
				return vec4(out[0], out[1], out[2], out[3]);
			#else
				return vec4(this->x / scalar, this->y / scalar, this->z / scalar, this->w / scalar);
			#endif
		};

		// 	#ifdef __CUDACC__	// CUDA version
		// 		CUDA_DEVICE vec4 mul_cu(const mat4&) const;
		// 	#endif
	};
}
