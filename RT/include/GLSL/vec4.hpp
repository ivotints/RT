#pragma once

/*
{ x, y, z, w } Useful when accessing vectors that represent points or normals
{ r, g, b, a } Useful when accessing vectors that represent colors
{ s, t, p, q } Useful when accessing vectors that represent texture coordinates
*/

#include "GLSL/types.hpp"

namespace glsl {
	template<>
	struct alignas(16) vec<4> {
		union {
			struct { float x, y, z, w; };
			struct { float r, g, b, a; };
			struct { float s, t, p, q; };
			float data[4];
		};

		CUDA_DEVICE inline static int length(){return 4;};
		// CUDA_DEVICE inline static int getMaxIndex(){return length() - 1;};

		CUDA_DEVICE vec();
		CUDA_DEVICE vec(float, float, float, float);
		CUDA_DEVICE vec(float [4]);
		CUDA_DEVICE vec(const vec4&);
		CUDA_DEVICE vec(float scalar);
		CUDA_DEVICE vec(const vec<3>&, float);
		CUDA_DEVICE vec(float, const vec<3>&);
		CUDA_DEVICE vec(const vec<2>&, float, float);
		CUDA_DEVICE vec(float, float, const vec<2>&);

		CUDA_DEVICE float& operator[](int i) {
			return data[i];
		}

		CUDA_DEVICE const float& operator[](int i) const {
			return data[i];
		}

		CUDA_DEVICE  bool operator==(const vec4& v) const {
			vec4 result = *this - v;
			return std::fabs(result.x) < FLT_EPSILON &&
			std::fabs(result.y) < FLT_EPSILON &&
			std::fabs(result.z) < FLT_EPSILON &&
			std::fabs(result.w) < FLT_EPSILON;
		};

		CUDA_DEVICE  bool operator!=(const vec4& v) const {
			return !(*this == v);
		};

		CUDA_DEVICE vec4& operator=(const vec4& v) {
			this->x = v.x;
			this->y = v.y;
			this->z = v.z;
			this->w = v.w;
			return *this;
		}

		CUDA_DEVICE vec4 operator+(const vec4& v) const {
			#ifdef SSE4_1
				alignas(16) float out[4];
				__m128 _a = _mm_load_ps(this->data);
				__m128 _b = _mm_load_ps(v.data);
				__m128 _r = _mm_add_ps(_a, _b);
				_mm_store_ps(out, _r);
				return vec4(out[0], out[1], out[2], out[3]);
			#else
				return vec4(this->x + v.x, this->y + v.y, this->z + v.z, this->w + v.w);
			#endif
		};

		CUDA_DEVICE vec4 operator-(const vec4& v) const {
			#ifdef SSE4_1
				alignas(16) float out[4];
				__m128 _a = _mm_load_ps(this->data);
				__m128 _b = _mm_load_ps(v.data);
				__m128 _r = _mm_sub_ps(_a, _b);
				_mm_store_ps(out, _r);
				return vec4(out[0], out[1], out[2], out[3]);
			#else
				return vec4(this->x - v.x, this->y - v.y, this->z - v.z, this->w - v.w);
			#endif
		};

		CUDA_DEVICE vec4 operator*(const vec4& v) const {
			#ifdef SSE4_1
				alignas(16) float out[4];
				__m128 _a = _mm_load_ps(this->data);
				__m128 _b = _mm_load_ps(v.data);
				__m128 _r = _mm_mul_ps(_a, _b);
				_mm_store_ps(out, _r);
				return vec4(out[0], out[1], out[2], out[3]);
			#else
				return vec4(this->x * v.x, this->y * v.y, this->z * v.z, this->w * v.w);
			#endif
		};

		CUDA_DEVICE vec4 operator/(const vec4& v) const {
			#ifdef SSE4_1
				alignas(16) float out[4];
				__m128 _a = _mm_load_ps(this->data);
				__m128 _b = _mm_load_ps(v.data);
				__m128 _r = _mm_div_ps(_a, _b);
				_mm_store_ps(out, _r);
				return vec4(out[0], out[1], out[2], out[3]);
			#else
				return vec4(this->x / v.x, this->y / v.y, this->z / v.z, this->w / v.w);
			#endif
		};

		CUDA_DEVICE vec4 operator-() const {
			return vec4(-this->x, -this->y, -this->z, -this->w);
		};

		CUDA_DEVICE vec4 operator+(float scalar) const {
			#ifdef SSE4_1
				alignas(16) float out[4];
				__m128 _a = _mm_load_ps(this->data);
				__m128 _b = _mm_set1_ps(scalar);
				__m128 _r = _mm_add_ps(_a, _b);
				_mm_store_ps(out, _r);
				return vec4(out[0], out[1], out[2], out[3]);
			#else
				return vec4(this->x + scalar, this->y + scalar, this->z + scalar, this->w + scalar);
			#endif
		};

		CUDA_DEVICE vec4 operator-(float scalar) const {
			#ifdef SSE4_1
				alignas(16) float out[4];
				__m128 _a = _mm_load_ps(this->data);
				__m128 _b = _mm_set1_ps(scalar);
				__m128 _r = _mm_sub_ps(_a, _b);
				_mm_store_ps(out, _r);
				return vec4(out[0], out[1], out[2], out[3]);
			#else
				return vec4(this->x - scalar, this->y - scalar, this->z - scalar, this->w - scalar);
			#endif
		};

		CUDA_DEVICE vec4 operator*(float scalar) const {
			#ifdef SSE4_1
				alignas(16) float out[4];
				__m128 _a = _mm_load_ps(this->data);
				__m128 _b = _mm_set1_ps(scalar);
				__m128 _r = _mm_mul_ps(_a, _b);
				_mm_store_ps(out, _r);
				return vec4(out[0], out[1], out[2], out[3]);
			#else
				return vec4(this->x * scalar, this->y * scalar, this->z * scalar, this->w * scalar);
			#endif
		};

		CUDA_DEVICE vec4 operator/(float scalar) const {
			#ifdef SSE4_1
				alignas(16) float out[4];
				__m128 _a = _mm_load_ps(this->data);
				__m128 _b = _mm_set1_ps(scalar);
				__m128 _r = _mm_div_ps(_a, _b);
				_mm_store_ps(out, _r);
				return vec4(out[0], out[1], out[2], out[3]);
			#else
				return vec4(this->x / scalar, this->y / scalar, this->z / scalar, this->w / scalar);
			#endif
		};

		CUDA_DEVICE vec4 operator*(const mat4& m) const;
	};
}
