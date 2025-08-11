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

class Vector3 {
public:
    float x, y, z;

    Vector3() : x(0), y(0), z(0) {}
    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    // SSE4.1 версии
	#ifdef __SSE4_1__
		Vector3 add_sse4(const Vector3& v) const {
			__m128 a = _mm_set_ps(0, z, y, x);
			__m128 b = _mm_set_ps(0, v.z, v.y, v.x);
			__m128 r = _mm_add_ps(a, b);
			float temp[4];
			_mm_storeu_ps(temp, r);
			return Vector3(temp[0], temp[1], temp[2]);
		}

		Vector3 sub_sse4(const Vector3& v) const {
			__m128 a = _mm_set_ps(0, z, y, x);
			__m128 b = _mm_set_ps(0, v.z, v.y, v.x);
			__m128 r = _mm_sub_ps(a, b);
			float temp[4];
			_mm_storeu_ps(temp, r);
			return Vector3(temp[0], temp[1], temp[2]);
		}

		Vector3 mul_sse4(float scalar) const {
			__m128 a = _mm_set_ps(0, z, y, x);
			__m128 s = _mm_set1_ps(scalar);
			__m128 r = _mm_mul_ps(a, s);
			float temp[4];
			_mm_storeu_ps(temp, r);
			return Vector3(temp[0], temp[1], temp[2]);
		}

		Vector3 div_sse4(float scalar) const {
			__m128 a = _mm_set_ps(0, z, y, x);
			__m128 s = _mm_set1_ps(scalar);
			__m128 r = _mm_div_ps(a, s);
			float temp[4];
			_mm_storeu_ps(temp, r);
			return Vector3(temp[0], temp[1], temp[2]);
		}

		float dot_sse4(const Vector3& v) const {
			__m128 a = _mm_set_ps(0, z, y, x);
			__m128 b = _mm_set_ps(0, v.z, v.y, v.x);
			__m128 dp = _mm_dp_ps(a, b, 0x71);
			return _mm_cvtss_f32(dp);
		}
	#endif

	// SSE версии
	#ifdef __SSE__
		Vector3 add_sse(const Vector3& v) const {
			__m128 a = _mm_set_ps(0, z, y, x);
			__m128 b = _mm_set_ps(0, v.z, v.y, v.x);
			__m128 r = _mm_add_ps(a, b);
			float temp[4];
			_mm_storeu_ps(temp, r);
			return Vector3(temp[0], temp[1], temp[2]);
		}

		Vector3 sub_sse(const Vector3& v) const {
			__m128 a = _mm_set_ps(0, z, y, x);
			__m128 b = _mm_set_ps(0, v.z, v.y, v.x);
			__m128 r = _mm_sub_ps(a, b);
			float temp[4];
			_mm_storeu_ps(temp, r);
			return Vector3(temp[0], temp[1], temp[2]);
		}

		Vector3 mul_sse(float scalar) const {
			__m128 a = _mm_set_ps(0, z, y, x);
			__m128 s = _mm_set1_ps(scalar);
			__m128 r = _mm_mul_ps(a, s);
			float temp[4];
			_mm_storeu_ps(temp, r);
			return Vector3(temp[0], temp[1], temp[2]);
		}

		Vector3 div_sse(float scalar) const {
			__m128 a = _mm_set_ps(0, z, y, x);
			__m128 s = _mm_set1_ps(scalar);
			__m128 r = _mm_div_ps(a, s);
			float temp[4];
			_mm_storeu_ps(temp, r);
			return Vector3(temp[0], temp[1], temp[2]);
		}

		float dot_sse(const Vector3& v) const {
			__m128 a = _mm_set_ps(0, z, y, x);
			__m128 b = _mm_set_ps(0, v.z, v.y, v.x);
			__m128 r = _mm_mul_ps(a, b);
			float temp[4];
			_mm_storeu_ps(temp, r);
			return temp[0] + temp[1] + temp[2];
		}
	#endif

    // Чистый C++ вариант
    Vector3 add_cpp(const Vector3& v) const { return Vector3(x + v.x, y + v.y, z + v.z); }
    Vector3 sub_cpp(const Vector3& v) const { return Vector3(x - v.x, y - v.y, z - v.z); }
    Vector3 mul_cpp(float scalar) const { return Vector3(x * scalar, y * scalar, z * scalar); }
    Vector3 div_cpp(float scalar) const { return Vector3(x / scalar, y / scalar, z / scalar); }
    float dot_cpp(const Vector3& v) const { return x * v.x + y * v.y + z * v.z; }

    float length() const {
        return std::sqrt(dot(*this));
    }

    Vector3 normalize() const {
        float len = length();
        if (len == 0) return Vector3(0,0,0);
        return (*this) / len;
    }

    // Общие операторы, выбирающие реализацию
    Vector3 operator+(const Vector3& v) const {
		#ifdef __SSE4_1__
			return add_sse4(v);
		#elif defined(__SSE__)
			return add_sse(v);
		#else
        	return add_cpp(v);
		#endif
    }

    Vector3 operator-(const Vector3& v) const {
		#ifdef __SSE4_1__
        	return sub_sse4(v);
		#elif defined(__SSE__)
        	return sub_sse(v);
		#else
        	return sub_cpp(v);
		#endif
    }

    Vector3 operator*(float scalar) const {
		#ifdef __SSE4_1__
			return mul_sse4(scalar);
		#elif defined(__SSE__)
			return mul_sse(scalar);
		#else
			return mul_cpp(scalar);
		#endif
    }

    Vector3 operator/(float scalar) const {
		#ifdef __SSE4_1__
        	return div_sse4(scalar);
		#elif defined(__SSE__)
			return div_sse(scalar);
		#else
			return div_cpp(scalar);
		#endif
    }

    float dot(const Vector3& v) const {
		#ifdef __SSE4_1__
			return dot_sse4(v);
		#elif defined(__SSE__)
			return dot_sse(v);
		#else
			return dot_cpp(v);
		#endif
    }

	friend std::ostream& operator<<(std::ostream& os, const Vector3& v) {
		return os << "(" << RED << v.x << RESET << ", " << GRN << v.y << RESET << ", " << BLU << v.z << RESET << ")";
	}
};

// Для умножения скаляр * Vector3
inline Vector3 operator*(float scalar, const Vector3& v) {
    return v * scalar;
}
