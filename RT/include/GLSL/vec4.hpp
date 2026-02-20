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
			#ifdef SSE4_1
				__m128 m;
			#endif
		};

		CUDA_DEVICE static int length(){return 4;};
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
		#ifdef SSE4_1
			CUDA_DEVICE vec(__m128);
		#endif

		CUDA_DEVICE float& operator[](int i) {
			return data[i];
		}

		CUDA_DEVICE const float& operator[](int i) const {
			return data[i];
		}

		CUDA_DEVICE  bool operator==(const vec4& v) const {
			#ifdef SSE4_1
				// Загружаем this и v в регистры
				// __m128 _a = _mm_load_ps(this->data);
				// __m128 _b = _mm_load_ps(v.data);

				// Вычисляем разность
				__m128 diff = _mm_sub_ps(this->m, v.m);

				// Берём абсолютное значение: mask с отрицательным знаком
				__m128 abs_diff = _mm_andnot_ps(_mm_set1_ps(-0.0f), diff); // убираем знак

				// Сравниваем с FLT_EPSILON
				__m128 cmp = _mm_cmple_ps(abs_diff, _mm_set1_ps(FLT_EPSILON)); // поэлементно <= EPS

				// Собираем результат всех 4 элементов в маску
				return _mm_movemask_ps(cmp) == 0xF;  // если все 4 элемента <= EPS, вернёт true
			#else
				return std::fabs(this->x - v.x) < FLT_EPSILON &&
					std::fabs(this->y - v.y) < FLT_EPSILON &&
					std::fabs(this->z - v.z) < FLT_EPSILON &&
					std::fabs(this->w - v.w) < FLT_EPSILON;
			#endif
		};

		CUDA_DEVICE  bool operator!=(const vec4& v) const {
			return !(*this == v);
		};

		CUDA_DEVICE vec4& operator=(const vec4& v) {
			#ifdef SSE4_1
				this->m = v.m;
			#else
				this->x = v.x;
				this->y = v.y;
				this->z = v.z;
				this->w = v.w;
			#endif
			return *this;
		}

		CUDA_DEVICE vec4 operator+(const vec4& v) const {
			#ifdef SSE4_1
				// __m128 _a = _mm_load_ps(this->data);
				// __m128 _b = _mm_load_ps(v.data);
				__m128 _r = _mm_add_ps(this->m, v.m);
				return vec4(_r);
			#else
				return vec4(this->x + v.x, this->y + v.y, this->z + v.z, this->w + v.w);
			#endif
		};

		CUDA_DEVICE vec4& operator+=(const vec4& v) {
			#ifdef SSE4_1
				this->m = _mm_add_ps(this->m, v.m);
			#else
				this->x += v.x;
				this->y += v.y;
				this->z += v.z;
				this->w += v.w;
			#endif
				return *this;
		};

		CUDA_DEVICE vec4 operator-(const vec4& v) const {
			#ifdef SSE4_1
				// __m128 _a = _mm_load_ps(this->data);
				// __m128 _b = _mm_load_ps(v.data);
				__m128 _r = _mm_sub_ps(this->m, v.m);
				return vec4(_r);
			#else
				return vec4(this->x - v.x, this->y - v.y, this->z - v.z, this->w - v.w);
			#endif
		};

		CUDA_DEVICE vec4& operator-=(const vec4& v) {
			#ifdef SSE4_1
				this->m = _mm_sub_ps(this->m, v.m);
			#else
				this->x -= v.x;
				this->y -= v.y;
				this->z -= v.z;
				this->w -= v.w;
			#endif
				return *this;
		};

		CUDA_DEVICE vec4 operator*(const vec4& v) const {
			#ifdef SSE4_1
				// __m128 _a = _mm_load_ps(this->data);
				// __m128 _b = _mm_load_ps(v.data);
				__m128 _r = _mm_mul_ps(this->m, v.m);
				return vec4(_r);
			#else
				return vec4(this->x * v.x, this->y * v.y, this->z * v.z, this->w * v.w);
			#endif
		};

		CUDA_DEVICE vec4& operator*=(const vec4& v) {
			#ifdef SSE4_1
				this->m = _mm_mul_ps(this->m, v.m);
			#else
				this->x *= v.x;
				this->y *= v.y;
				this->z *= v.z;
				this->w *= v.w;
			#endif
				return *this;
		};

		CUDA_DEVICE vec4 operator/(const vec4& v) const {
			#ifdef SSE4_1
				// __m128 _a = _mm_load_ps(this->data);
				// __m128 _b = _mm_load_ps(v.data);
				__m128 _r = _mm_div_ps(this->m, v.m);
				return vec4(_r);
			#else
				return vec4(this->x / v.x, this->y / v.y, this->z / v.z, this->w / v.w);
			#endif
		};

		CUDA_DEVICE vec4& operator/=(const vec4& v)
		{
			#ifdef SSE4_1
				this->m = _mm_div_ps(this->m, v.m);
			#else
				this->x /= v.x;
				this->y /= v.y;
				this->z /= v.z;
				this->w /= v.w;
			#endif
				return *this;
		}

		CUDA_DEVICE vec4 operator-() const {
			return vec4(-this->x, -this->y, -this->z, -this->w);
		};

		CUDA_DEVICE vec4 operator+(float scalar) const {
			#ifdef SSE4_1
				// __m128 _a = _mm_load_ps(this->data);
				__m128 _b = _mm_set1_ps(scalar);
				__m128 _r = _mm_add_ps(this->m, _b);
				return vec4(_r);
			#else
				return vec4(this->x + scalar, this->y + scalar, this->z + scalar, this->w + scalar);
			#endif
		};

		CUDA_DEVICE vec4 operator-(float scalar) const {
			#ifdef SSE4_1
				// __m128 _a = _mm_load_ps(this->data);
				__m128 _b = _mm_set1_ps(scalar);
				__m128 _r = _mm_sub_ps(this->m, _b);
				return vec4(_r);
			#else
				return vec4(this->x - scalar, this->y - scalar, this->z - scalar, this->w - scalar);
			#endif
		};

		CUDA_DEVICE vec4 operator*(float scalar) const {
			#ifdef SSE4_1
				// __m128 _a = _mm_load_ps(this->data);
				__m128 _b = _mm_set1_ps(scalar);
				__m128 _r = _mm_mul_ps(this->m, _b);
				return vec4(_r);
			#else
				return vec4(this->x * scalar, this->y * scalar, this->z * scalar, this->w * scalar);
			#endif
		};

		CUDA_DEVICE vec4 operator/(float scalar) const {
			#ifdef SSE4_1
				// __m128 _a = _mm_load_ps(this->data);
				__m128 _b = _mm_set1_ps(scalar);
				__m128 _r = _mm_div_ps(this->m, _b);
				return vec4(_r);
			#else
				return vec4(this->x / scalar, this->y / scalar, this->z / scalar, this->w / scalar);
			#endif
		};

		CUDA_DEVICE vec4 min(const vec4 v) const {
			#ifdef SSE4_1
				// Load this->data into SSE register
				// __m128 _a = _mm_load_ps(this->data);           // assumes this->data is aligned float[4]

				// Load input vector v into SSE register
				// __m128 _b = _mm_load_ps(v.data);

				// Compute element-wise minimum
				__m128 _r = _mm_min_ps(this->m, v.m);

				// Directly construct vec4 from __m128
				return vec4(_r);  // assumes vec4 has a constructor vec4(__m128)
			#else
				return vec4(
					std::min(this->x, v.x),
					std::min(this->y, v.y),
					std::min(this->z, v.z),
					std::min(this->w, v.w)
				);
			#endif
		}

		CUDA_DEVICE vec4 max(const vec4 v) const {
			#ifdef SSE4_1
				// Load this->data into SSE register
				// __m128 _a = _mm_load_ps(this->data);           // assumes this->data is aligned float[4]

				// Load input vector v into SSE register
				// __m128 _b = _mm_load_ps(v.data);

				// Compute element-wise minimum
				__m128 _r = _mm_max_ps(this->m, v.m);

				// Directly construct vec4 from __m128
				return vec4(_r);  // assumes vec4 has a constructor vec4(__m128)
			#else
				return vec4(
					std::max(this->x, v.x),
					std::max(this->y, v.y),
					std::max(this->z, v.z),
					std::max(this->w, v.w)
				);
			#endif
		}

		CUDA_DEVICE vec4 operator*(const mat4&) const;
	};
}
