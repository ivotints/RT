#include "glsl.hpp"

namespace glsl {
	inline float& vec4::operator[](int idx) {
		switch (idx)
		{
		case 0:
				return this->x;
			break;
		case 1:
				return this->y;
			break;
		case 2:
				return this->z;
			break;
		case 3:
				return this->w;
			break;
		default:
				return this->w;
			break;
		}
	}

	inline bool vec4::operator==(const vec4& other) const {
		return std::fabs(this->x - other.x) < FLT_EPSILON &&
			std::fabs(this->y - other.y) < FLT_EPSILON  &&
			std::fabs(this->z - other.z) < FLT_EPSILON  &&
			std::fabs(this->w - other.w) < FLT_EPSILON;
	}
	
	inline bool vec4::operator!=(const vec4& other) const {
		return !(*this == other);
	}
	
	inline vec4& vec4::operator=(const vec4& other) {
			if (this == &other)
				return *this;
			this->x = other.x;
			this->y = other.y;
			this->z = other.z;
			this->w = other.w;
			this->r = this->x;
			this->g = this->y;
			this->b = this->z;
			this->a = this->w;
			this->s = this->x;
			this->t = this->y;
			this->p = this->z;
			this->q = this->w;
	}
	
	inline vec4 vec4::operator+(const vec4& other) const {
		#ifdef SSE4_1
			__m128 a = _mm_load_ps(this);
			__m128 b = _mm_load_ps(&other);
			__m128 r = _mm_add_ps(a, b);
			alignas(16) float out[4];
			_mm_store_ps(out, r);
			return vec4(out[0], out[1], out[2], out[3]);
		#else
			return vec4(this->x + other.x, this->y + other.y, this->z + other.z, this->w + other.w);
		#endif
	}
	
	inline vec4 vec4::operator-(const vec4& other) const {
		#ifdef SSE4_1
			__m128 a = _mm_load_ps(this);
			__m128 b = _mm_load_ps(&other);
			__m128 r = _mm_sub_ps(a, b);
			alignas(16) float out[4];
			_mm_store_ps(out, r);
			return vec4(out[0], out[1], out[2], out[3]);
		#else
			return vec4(this->x - other.x, this->y - other.y, this->z - other.z, this->w - other.w);
		#endif
	}

	inline vec4 vec4::operator*(const vec4& other) const {
		#ifdef SSE4_1
			__m128 a = _mm_load_ps(this);
			__m128 b = _mm_load_ps(&other);
			__m128 r = _mm_mul_ps(a, b);
			alignas(16) float out[4];
			_mm_store_ps(out, r);
			return vec4(out[0], out[1], out[2], out[3]);
		#else
			return vec4(this->x * other.x, this->y * other.y, this->z * other.z, this->w * other.w);
		#endif
	}

	inline vec4 vec4::operator/(const vec4& other) const {
		#ifdef SSE4_1
			__m128 a = _mm_load_ps(this);
			__m128 b = _mm_load_ps(&other);
			__m128 r = _mm_div_ps(a, b);
			alignas(16) float out[4];
			_mm_store_ps(out, r);
			return vec4(out[0], out[1], out[2], out[3]);
		#else
			return vec4(this->x / other.x, this->y / other.y, this->z / other.z, this->w / other.w);
		#endif
	}

	inline vec4 vec4::operator+(const float scalar) const {
		#ifdef SSE4_1
			__m128 a = _mm_load_ps(this);
			__m128 s = _mm_set1_ps(scalar);
			__m128 r = _mm_add_ps(a, s);
			alignas(16) float out[4];
			_mm_store_ps(out, r);
			return vec4(out[0], out[1], out[2], out[3]);
		#else
			return vec4(this->x + scalar, this->y + scalar, this->z + scalar, this->w + scalar);
		#endif
	}

	inline vec4 vec4::operator-(const float scalar) const {
		#ifdef SSE4_1
			__m128 a = _mm_load_ps(this);
			__m128 s = _mm_set1_ps(scalar);
			__m128 r = _mm_sub_ps(a, s);
			alignas(16) float out[4];
			_mm_store_ps(out, r);
			return vec4(out[0], out[1], out[2], out[3]);
		#else
			return vec4(this->x - scalar, this->y - scalar, this->z - scalar, this->w - scalar);
		#endif
	}

	inline vec4 vec4::operator*(const float scalar) const {
		#ifdef SSE4_1
			__m128 a = _mm_load_ps(this);
			__m128 s = _mm_set1_ps(scalar);
			__m128 r = _mm_mul_ps(a, s);
			alignas(16) float out[4];
			_mm_store_ps(out, r);
			return vec4(out[0], out[1], out[2], out[3]);
		#else
			return vec4(this->x * scalar, this->y * scalar, this->z * scalar, this->w * scalar);
		#endif
	}
	
	inline vec4 vec4::operator/(const float scalar) const {
		#ifdef SSE4_1
			__m128 a = _mm_load_ps(this);
			__m128 s = _mm_set1_ps(scalar);
			__m128 r = _mm_div_ps(a, s);
			alignas(16) float out[4];
			_mm_store_ps(out, r);
			return vec4(out[0], out[1], out[2], out[3]);
		#else
			return vec4(this->x / scalar, this->y / scalar, this->z / scalar, this->w / scalar);
		#endif
	}

	inline vec4 vec4::operator-() const {
		return vec4(-this->x, -this->y, -this->z, -this->w);
	}

	inline vec4 vec4::operator*(const mat4 m) const {
		return vec4(dot(*this, m.data_v[0]), dot(*this, m.data_v[1]), dot(*this, m.data_v[2]), dot(*this, m.data_v[3]));
	}
}
