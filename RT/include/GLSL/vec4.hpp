#pragma once

/*
{ x, y, z, w } Useful when accessing vectors that represent points or normals
{ r, g, b, a } Useful when accessing vectors that represent colors
{ s, t, p, q } Useful when accessing vectors that represent texture coordinates
*/

#pragma once

#include "GLSL/types.hpp"

namespace glsl {
	template<typename T>
	struct vec<4, T> {
		union {
			struct { T x, y, z, w; };
			struct { T r, g, b, a; };
			struct { T s, t, p, q; };
			T data[4];
    	};

		CUDA_HOST CUDA_DEVICE static constexpr int length(){return 4;};

		CUDA_HOST CUDA_DEVICE vec()
			: x(0), y(0), z(0), w(0)
		{};

		CUDA_HOST CUDA_DEVICE vec(T _x, T _y, T _z, T _w)
			: x(_x), y(_y), z(_z), w(_w)
		{}

		CUDA_HOST CUDA_DEVICE vec(const vec<4, T>& v)
			: x(v.x), y(v.y), z(v.z), w(v.w)
		{};

		CUDA_HOST CUDA_DEVICE vec(T scalar)
			: x(scalar), y(scalar), z(scalar), w(scalar)
		{};

		CUDA_HOST CUDA_DEVICE vec(const vec<3, T>& v, T _w)
			: x(v.x), y(v.y), z(v.z), w(_w)
		{};

		CUDA_HOST CUDA_DEVICE vec(T _x, const vec<3, T>& v)
			: x(_x), y(v.x), z(v.y), w(v.z)
		{};

		CUDA_HOST CUDA_DEVICE vec(const vec<2, T>& v, T _z, T _w)
			: x(v.x), y(v.y), z(_z), w(_w)
		{};

		CUDA_HOST CUDA_DEVICE vec(T _x, T _y, const vec<2, T>& v)
			: x(_x), y(_y), z(v.x), w(v.y)
		{};

		CUDA_HOST CUDA_DEVICE inline T & operator[](int i) {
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

		CUDA_HOST CUDA_DEVICE inline T const& operator[](int i) const {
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

		CUDA_HOST CUDA_DEVICE bool operator==(const vec<4, T>& v) const {
			vec<4, T> result = *this - v;
			return std::fabs(result.x) < std::numeric_limits<T>::epsilon() &&
			std::fabs(result.y) < std::numeric_limits<T>::epsilon()  &&
			std::fabs(result.z) < std::numeric_limits<T>::epsilon() &&
			std::fabs(result.w) < std::numeric_limits<T>::epsilon();
		};

		CUDA_HOST CUDA_DEVICE bool operator!=(const vec<4, T>& v) const {
			return !(*this == v);
		};

		CUDA_HOST CUDA_DEVICE vec<4, T>& operator=(const vec<4, T>& v) {
			this->x = v.x;
			this->y = v.y;
			this->z = v.z;
			this->w = v.w;
			return *this;
		}

		CUDA_HOST CUDA_DEVICE vec<4, T> operator+(const vec<4, T>& v) const {
			return vec4(this->x + v.x, this->y + v.y, this->z + v.z, this->w + v.w);
		};

		CUDA_HOST CUDA_DEVICE vec<4, T> operator-(const vec<4, T>& v) const {
			return vec4(this->x - v.x, this->y - v.y, this->z - v.z, this->w - v.w);
		};

		CUDA_HOST CUDA_DEVICE vec<4, T> operator*(const vec<4, T>& v) const {
			return vec4(this->x * v.x, this->y * v.y, this->z * v.z, this->w * v.w);
		};

		CUDA_HOST CUDA_DEVICE vec<4, T> operator/(const vec<4, T>& v) const {
			return vec4(this->x / v.x, this->y / v.y, this->z / v.z, this->w / v.w);
		};

		CUDA_HOST CUDA_DEVICE vec<4, T> operator-() const {
			return vec4(-this->x, -this->y, -this->z, -this->w);
		};

		CUDA_HOST CUDA_DEVICE vec<4, T> operator+(T scalar) const {
			return vec4(this->x + scalar, this->y + scalar, this->z + scalar, this->w + scalar);
		};

		CUDA_HOST CUDA_DEVICE vec<4, T> operator-(T scalar) const {
			return vec4(this->x - scalar, this->y - scalar, this->z - scalar, this->w - scalar);
		};

		CUDA_HOST CUDA_DEVICE vec<4, T> operator*(T scalar) const {
			return vec4(this->x * scalar, this->y * scalar, this->z * scalar, this->w * scalar);
		};

		CUDA_HOST CUDA_DEVICE vec<4, T> operator/(T scalar) const {
			return vec4(this->x / scalar, this->y / scalar, this->z / scalar, this->w / scalar);
		};
	};
}

// 	inline bool operator==(const vec4& other) const {
// 		return std::fabs(this->x - other.x) < FLT_EPSILON &&
// 			std::fabs(this->y - other.y) < FLT_EPSILON  &&
// 			std::fabs(this->z - other.z) < FLT_EPSILON  &&
// 			std::fabs(this->w - other.w) < FLT_EPSILON;
// 	}
	
// 	inline bool operator!=(const vec4& other) const {
// 		return !(*this == other);
// 	}
	
// 	inline vec4& operator=(const vec4& other) {
// 			if (this == &other)
// 				return *this;
// 			this->x = other.x;
// 			this->y = other.y;
// 			this->z = other.z;
// 			this->w = other.w;
// 			this->r = this->x;
// 			this->g = this->y;
// 			this->b = this->z;
// 			this->a = this->w;
// 			this->s = this->x;
// 			this->t = this->y;
// 			this->p = this->z;
// 			this->q = this->w;
// 	}
	
// 	inline vec4 operator+(const vec4& other) const {
// 		#ifdef SSE4_1
// 			__m128 _a = _mm_load_ps(this->data);
// 			__m128 _b = _mm_load_ps(other.data);
// 			__m128 _r = _mm_add_ps(_a, _b);
// 			alignas(16) float out[4];
// 			_mm_store_ps(out, _r);
// 			return vec4(out[0], out[1], out[2], out[3]);
// 		#else
// 			return vec4(this->x + other.x, this->y + other.y, this->z + other.z, this->w + other.w);
// 		#endif
// 	}
	
// 	inline vec4 operator-(const vec4& other) const {
// 		#ifdef SSE4_1
// 			__m128 _a = _mm_load_ps(this->data);
// 			__m128 _b = _mm_load_ps(other.data);
// 			__m128 _r = _mm_sub_ps(_a, _b);
// 			alignas(16) float out[4];
// 			_mm_store_ps(out, _r);
// 			return vec4(out[0], out[1], out[2], out[3]);
// 		#else
// 			return vec4(this->x - other.x, this->y - other.y, this->z - other.z, this->w - other.w);
// 		#endif
// 	}

// 	inline vec4 operator*(const vec4& other) const {
// 		#ifdef SSE4_1
// 			__m128 _a = _mm_load_ps(this->data);
// 			__m128 _b = _mm_load_ps(other.data);
// 			__m128 _r = _mm_mul_ps(_a, _b);
// 			alignas(16) float out[4];
// 			_mm_store_ps(out, _r);
// 			return vec4(out[0], out[1], out[2], out[3]);
// 		#else
// 			return vec4(this->x * other.x, this->y * other.y, this->z * other.z, this->w * other.w);
// 		#endif
// 	}

// 	inline vec4 operator/(const vec4& other) const {
// 		#ifdef SSE4_1
// 			__m128 _a = _mm_load_ps(this->data);
// 			__m128 _b = _mm_load_ps(other.data);
// 			__m128 _r = _mm_div_ps(_a, _b);
// 			alignas(16) float out[4];
// 			_mm_store_ps(out, _r);
// 			return vec4(out[0], out[1], out[2], out[3]);
// 		#else
// 			return vec4(this->x / other.x, this->y / other.y, this->z / other.z, this->w / other.w);
// 		#endif
// 	}

// 	inline vec4 operator+(const float scalar) const {
// 		#ifdef SSE4_1
// 			__m128 _a = _mm_load_ps(this->data);
// 			__m128 _s = _mm_set1_ps(scalar);
// 			__m128 _r = _mm_add_ps(_a, _s);
// 			alignas(16) float out[4];
// 			_mm_store_ps(out, _r);
// 			return vec4(out[0], out[1], out[2], out[3]);
// 		#else
// 			return vec4(this->x + scalar, this->y + scalar, this->z + scalar, this->w + scalar);
// 		#endif
// 	}

// 	inline vec4 operator-(const float scalar) const {
// 		#ifdef SSE4_1
// 			__m128 _a = _mm_load_ps(this->data);
// 			__m128 _s = _mm_set1_ps(scalar);
// 			__m128 _r = _mm_sub_ps(_a, _s);
// 			alignas(16) float out[4];
// 			_mm_store_ps(out, _r);
// 			return vec4(out[0], out[1], out[2], out[3]);
// 		#else
// 			return vec4(this->x - scalar, this->y - scalar, this->z - scalar, this->w - scalar);
// 		#endif
// 	}

// 	inline vec4 operator*(const float scalar) const {
// 		#ifdef SSE4_1
// 			__m128 _a = _mm_load_ps(this->data);
// 			__m128 _s = _mm_set1_ps(scalar);
// 			__m128 _r = _mm_mul_ps(_a, _s);
// 			alignas(16) float out[4];
// 			_mm_store_ps(out, _r);
// 			return vec4(out[0], out[1], out[2], out[3]);
// 		#else
// 			return vec4(this->x * scalar, this->y * scalar, this->z * scalar, this->w * scalar);
// 		#endif
// 	}
	
// 	inline vec4 operator/(const float scalar) const {
// 		#ifdef SSE4_1
// 			__m128 _a = _mm_load_ps(this->data);
// 			__m128 _s = _mm_set1_ps(scalar);
// 			__m128 _r = _mm_div_ps(_a, _s);
// 			alignas(16) float out[4];
// 			_mm_store_ps(out, _r);
// 			return vec4(out[0], out[1], out[2], out[3]);
// 		#else
// 			return vec4(this->x / scalar, this->y / scalar, this->z / scalar, this->w / scalar);
// 		#endif
// 	}

// 	inline vec4 operator-() const {
// 		return vec4(-this->x, -this->y, -this->z, -this->w);
// 	}

// 	#ifdef __CUDACC__	// CUDA version
// 		CUDA_DEVICE vec4 mul_cu(const mat4&) const;
// 	#endif
// };
