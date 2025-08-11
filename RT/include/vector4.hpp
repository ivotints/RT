#include <iostream>
#include <cmath>
#include "ANSI_color_codes.hpp"

#ifdef __SSE4_1__
	#include <smmintrin.h>
	#pragma message("SSE4.1 block enabled")
#elif defined(__SSE__)
	#include <xmmintrin.h>
	#pragma message("SSE block enabled")
#endif

class Vector4 {
public:
    float x, y, z, w;

    Vector4() : x(0), y(0), z(0) {}
    Vector4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}

    // SSE4.1 версии
	#ifdef __SSE4_1__
		Vector4 add_sse4(const Vector4& v) const {
			__m128 a = _mm_set_ps(w, z, y, x);
			__m128 b = _mm_set_ps(v.w, v.z, v.y, v.x);
			__m128 r = _mm_add_ps(a, b);
			float temp[4];
			_mm_storeu_ps(temp, r);
			return Vector4(temp[0], temp[1], temp[2], temp[3]);
		}

		Vector4 sub_sse4(const Vector4& v) const {
			__m128 a = _mm_set_ps(w, z, y, x);
			__m128 b = _mm_set_ps(v.w, v.z, v.y, v.x);
			__m128 r = _mm_sub_ps(a, b);
			float temp[4];
			_mm_storeu_ps(temp, r);
			return Vector4(temp[0], temp[1], temp[2], temp[3]);
		}

		Vector4 mul_sse4(float scalar) const {
			__m128 a = _mm_set_ps(w, z, y, x);
			__m128 s = _mm_set1_ps(scalar);
			__m128 r = _mm_mul_ps(a, s);
			float temp[4];
			_mm_storeu_ps(temp, r);
			return Vector4(temp[0], temp[1], temp[2], temp[3]);
		}

		Vector4 div_sse4(float scalar) const {
			__m128 a = _mm_set_ps(w, z, y, x);
			__m128 s = _mm_set1_ps(scalar);
			__m128 r = _mm_div_ps(a, s);
			float temp[4];
			_mm_storeu_ps(temp, r);
			return Vector4(temp[0], temp[1], temp[2], temp[3]);
		}

		float dot_sse4(const Vector4& v) const {
			__m128 a = _mm_set_ps(w, z, y, x);
			__m128 b = _mm_set_ps(v.w, v.z, v.y, v.x);
			__m128 dp = _mm_dp_ps(a, b, 0x71);
			return _mm_cvtss_f32(dp);
		}
	#endif

	// SSE версии
	#ifdef __SSE__
		Vector4 add_sse(const Vector4& v) const {
			__m128 a = _mm_set_ps(w, z, y, x);
			__m128 b = _mm_set_ps(v.w, v.z, v.y, v.x);
			__m128 r = _mm_add_ps(a, b);
			float temp[4];
			_mm_storeu_ps(temp, r);
			return Vector4(temp[0], temp[1], temp[2], temp[3]);
		}

		Vector4 sub_sse(const Vector4& v) const {
			__m128 a = _mm_set_ps(w, z, y, x);
			__m128 b = _mm_set_ps(v.w, v.z, v.y, v.x);
			__m128 r = _mm_sub_ps(a, b);
			float temp[4];
			_mm_storeu_ps(temp, r);
			return Vector4(temp[0], temp[1], temp[2], temp[3]);
		}

		Vector4 mul_sse(float scalar) const {
			__m128 a = _mm_set_ps(w, z, y, x);
			__m128 s = _mm_set1_ps(scalar);
			__m128 r = _mm_mul_ps(a, s);
			float temp[4];
			_mm_storeu_ps(temp, r);
			return Vector4(temp[0], temp[1], temp[2], temp[3]);
		}

		Vector4 div_sse(float scalar) const {
			__m128 a = _mm_set_ps(w, z, y, x);
			__m128 s = _mm_set1_ps(scalar);
			__m128 r = _mm_div_ps(a, s);
			float temp[4];
			_mm_storeu_ps(temp, r);
			return Vector4(temp[0], temp[1], temp[2], temp[3]);
		}

		float dot_sse(const Vector4& v) const {
			__m128 a = _mm_set_ps(w, z, y, x);
			__m128 b = _mm_set_ps(v.w, v.z, v.y, v.x);
			__m128 r = _mm_mul_ps(a, b);
			float temp[4];
			_mm_storeu_ps(temp, r);
			return temp[0] + temp[1] + temp[2] + temp[3];
		}
	#endif

    // Чистый C++ вариант
    Vector4 add_cpp(const Vector4& v) const { return Vector4(x + v.x, y + v.y, z + v.z, w + v.w); }
    Vector4 sub_cpp(const Vector4& v) const { return Vector4(x - v.x, y - v.y, z - v.z, w - v.w); }
    Vector4 mul_cpp(float scalar) const { return Vector4(x * scalar, y * scalar, z * scalar, w * scalar); }
    Vector4 div_cpp(float scalar) const { return Vector4(x / scalar, y / scalar, z / scalar, w / scalar); }
    float dot_cpp(const Vector4& v) const { return x * v.x + y * v.y + z * v.z + w * v.w; }

    float length() const {
        return std::sqrt(dot(*this));
    }

    Vector4 normalize() const {
        float len = length();
        if (len == 0) return Vector4(0,0,0,0);
        return (*this) / len;
    }

    // Общие операторы, выбирающие реализацию
    Vector4 operator+(const Vector4& v) const {
		#ifdef __SSE4_1__
			return add_sse4(v);
		#elif defined(__SSE__)
			return add_sse(v);
		#else
        	return add_cpp(v);
		#endif
    }

    Vector4 operator-(const Vector4& v) const {
		#ifdef __SSE4_1__
        	return sub_sse4(v);
		#elif defined(__SSE__)
        	return sub_sse(v);
		#else
        	return sub_cpp(v);
		#endif
    }

    Vector4 operator*(float scalar) const {
		#ifdef __SSE4_1__
			return mul_sse4(scalar);
		#elif defined(__SSE__)
			return mul_sse(scalar);
		#else
			return mul_cpp(scalar);
		#endif
    }

    Vector4 operator/(float scalar) const {
		#ifdef __SSE4_1__
        	return div_sse4(scalar);
		#elif defined(__SSE__)
			return div_sse(scalar);
		#else
			return div_cpp(scalar);
		#endif
    }

    float dot(const Vector4& v) const {
		#ifdef __SSE4_1__
			return dot_sse4(v);
		#elif defined(__SSE__)
			return dot_sse(v);
		#else
			return dot_cpp(v);
		#endif
    }

	friend std::ostream& operator<<(std::ostream& os, const Vector4& v) {
		return os << "(" << RED << v.x << RESET << ", " << GRN << v.y << RESET << ", " << BLU << v.z << RESET << ", " << YEL << v.w << RESET << ")";
	}
};

// Для умножения скаляр * Vector4
inline Vector4 operator*(float scalar, const Vector4& v) {
    return v * scalar;
}
