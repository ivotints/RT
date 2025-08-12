#include "vector3.h"

Vector3::Vector3() : x(0), y(0), z(0) {}
Vector3::Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

// SSE4.1 версии
#ifdef __SSE4_1__
	Vector3 Vector3::add_sse4(const Vector3& v) const {
		__m128 a = _mm_set_ps(0.0f, z, y, x);
		__m128 b = _mm_set_ps(0.0f, v.z, v.y, v.x);
		__m128 r = _mm_add_ps(a, b);

		union { __m128 m; float f[4]; } u;
		u.m = r;
		return Vector3(u.f[0], u.f[1], u.f[2]);
	}

	Vector3 Vector3::sub_sse4(const Vector3& v) const {
		__m128 a = _mm_set_ps(0, z, y, x);
		__m128 b = _mm_set_ps(0, v.z, v.y, v.x);
		__m128 r = _mm_sub_ps(a, b);

		union { __m128 m; float f[4]; } u;
		u.m = r;
		return Vector3(u.f[0], u.f[1], u.f[2]);
	}

	Vector3 Vector3::mul_sse4(float scalar) const {
		__m128 a = _mm_set_ps(0, z, y, x);
		__m128 s = _mm_set1_ps(scalar);
		__m128 r = _mm_mul_ps(a, s);

		union { __m128 m; float f[4]; } u;
		u.m = r;
		return Vector3(u.f[0], u.f[1], u.f[2]);
	}

	Vector3 Vector3::div_sse4(float scalar) const {
		__m128 a = _mm_set_ps(0, z, y, x);
		__m128 s = _mm_set1_ps(scalar);
		__m128 r = _mm_div_ps(a, s);

		union { __m128 m; float f[4]; } u;
		u.m = r;
		return Vector3(u.f[0], u.f[1], u.f[2]);
	}

	float Vector3::dot_sse4(const Vector3& v) const {
		__m128 a = _mm_set_ps(0, z, y, x);
		__m128 b = _mm_set_ps(0, v.z, v.y, v.x);
		__m128 dp = _mm_dp_ps(a, b, 0x71);

		return _mm_cvtss_f32(dp);
	}

	Vector3 Vector3::cross_sse4(const Vector3& v) const {
		const int YZX = _MM_SHUFFLE(3, 0, 2, 1);
		__m128 a = _mm_set_ps(0.0f, z, y, x);
		__m128 b = _mm_set_ps(0.0f, v.z, v.y, v.x);
		__m128 a_yzx = _mm_shuffle_ps(a, a, YZX);
		__m128 b_yzx = _mm_shuffle_ps(b, b, YZX);
		__m128 mul1 = _mm_mul_ps(a, b_yzx);
		__m128 mul2 = _mm_mul_ps(a_yzx, b);
		__m128 c = _mm_sub_ps(mul1, mul2);
		__m128 c_yzx = _mm_shuffle_ps(c, c, YZX);

		union { __m128 m; float f[4]; } u;
		u.m = r;
		return Vector3(u.f[0], u.f[1], u.f[2]);
	}
#endif

// SSE версии
#ifdef __SSE__
	Vector3 Vector3::add_sse(const Vector3& v) const {
		__m128 a = _mm_set_ps(0, z, y, x);											// create __m128 a (w, z, y, x)
		__m128 b = _mm_set_ps(0, v.z, v.y, v.x);									// create __m128 b (w, z, y, x)
		__m128 r = _mm_add_ps(a, b);												// a.w + b.w; a.z + b.z; a.y + b.y; a.x + b.x; 

		union { __m128 m; float f[4]; } u;
		u.m = r;
		return Vector3(u.f[0], u.f[1], u.f[2]);
		// Previous solution to return vector:
		// float cx = _mm_cvtss_f32(r);												// Extracts a SP floating-point value from the first vector element of an __m128
		// float cy = _mm_cvtss_f32(_mm_shuffle_ps(r, r, _MM_SHUFFLE(3, 2, 1, 1)));	// _mm_shuffle_ps - (r.w, r.z, r.y, r.y)
		// float cz = _mm_cvtss_f32(_mm_shuffle_ps(r, r, _MM_SHUFFLE(3, 2, 1, 2)));	// _mm_shuffle_ps - (r.w, r.z, r.y, r.z)
		// return Vector3(cx, cy, cz);
	}

	Vector3 Vector3::sub_sse(const Vector3& v) const {
		__m128 a = _mm_set_ps(0, z, y, x);
		__m128 b = _mm_set_ps(0, v.z, v.y, v.x);
		__m128 r = _mm_sub_ps(a, b);

		union { __m128 m; float f[4]; } u;
		u.m = r;
		return Vector3(u.f[0], u.f[1], u.f[2]);
	}

	Vector3 Vector3::mul_sse(float scalar) const {
		__m128 a = _mm_set_ps(0, z, y, x);
		__m128 s = _mm_set1_ps(scalar);
		__m128 r = _mm_mul_ps(a, s);

		union { __m128 m; float f[4]; } u;
		u.m = r;
		return Vector3(u.f[0], u.f[1], u.f[2]);
	}

	Vector3 Vector3::div_sse(float scalar) const {
		__m128 a = _mm_set_ps(0, z, y, x);
		__m128 s = _mm_set1_ps(scalar);
		__m128 r = _mm_div_ps(a, s);

		union { __m128 m; float f[4]; } u;
		u.m = r;
		return Vector3(u.f[0], u.f[1], u.f[2]);
	}
	
	float Vector3::dot_sse(const Vector3& v) const {
		__m128 a = _mm_set_ps(0.0f, z, y, x);
		__m128 b = _mm_set_ps(0.0f, v.z, v.y, v.x);
		__m128 r = _mm_mul_ps(a, b);

		__m128 shuf = _mm_shuffle_ps(r, r, _MM_SHUFFLE(2, 1, 0, 3));
		__m128 sums = _mm_add_ps(r, shuf);
		shuf = _mm_shuffle_ps(sums, sums, _MM_SHUFFLE(1, 0, 3, 2));
		sums = _mm_add_ps(sums, shuf);

		return _mm_cvtss_f32(sums);
	}

	//c=(yz′ − zy′,zx′ − xz′, xy′ − yx′)
	Vector3 Vector3::cross_sse(const Vector3& v) const {
		__m128 a = _mm_set_ps(0.0f, z, y, x);
		__m128 b = _mm_set_ps(0.0f, v.z, v.y, v.x);
		const int YZX = _MM_SHUFFLE(3, 0, 2, 1);
		__m128 a_yzx = _mm_shuffle_ps(a, a, YZX);
		__m128 b_yzx = _mm_shuffle_ps(b, b, YZX);
		__m128 c = _mm_sub_ps(
			_mm_mul_ps(a, b_yzx),
			_mm_mul_ps(a_yzx, b)
		);
		c = _mm_shuffle_ps(c, c, YZX);

		union { __m128 m; float f[4]; } u;
		u.m = c;
		return Vector3(u.f[0], u.f[1], u.f[2]);
	}
#endif

// Чистый C++ вариант
Vector3 Vector3::add_cpp(const Vector3& v) const { return Vector3(x + v.x, y + v.y, z + v.z); }
Vector3 Vector3::sub_cpp(const Vector3& v) const { return Vector3(x - v.x, y - v.y, z - v.z); }
Vector3 Vector3::mul_cpp(float scalar) const { return Vector3(x * scalar, y * scalar, z * scalar); }
Vector3 Vector3::div_cpp(float scalar) const { return Vector3(x / scalar, y / scalar, z / scalar); }
float Vector3::dot_cpp(const Vector3& v) const { return x * v.x + y * v.y + z * v.z; }
Vector3 Vector3::cross_cpp(const Vector3& v) const { return Vector3{y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x}; }

// Общие операторы, выбирающие реализацию
float Vector3::length() const {
	return std::sqrt(dot(*this));
}

Vector3 Vector3::normalize() const {
	float len = length();
	if (len == 0) return Vector3(0,0,0);
	return (*this) / len;
}

Vector3 Vector3::operator+(const Vector3& v) const {
	#ifdef __SSE4_1__
		return add_sse4(v);
	#elif defined(__SSE__)
		return add_sse(v);
	#else
	   	return add_cpp(v);
	#endif
}

Vector3 Vector3::operator-(const Vector3& v) const {
	#ifdef __SSE4_1__
	   	return sub_sse4(v);
	#elif defined(__SSE__)
	   	return sub_sse(v);
	#else
	   	return sub_cpp(v);
	#endif
}

Vector3 Vector3::operator*(float scalar) const {
	#ifdef __SSE4_1__
		return mul_sse4(scalar);
	#elif defined(__SSE__)
		return mul_sse(scalar);
	#else
		return mul_cpp(scalar);
	#endif
}

Vector3 Vector3::operator/(float scalar) const {
	#ifdef __SSE4_1__
	   	return div_sse4(scalar);
	#elif defined(__SSE__)
		return div_sse(scalar);
	#else
		return div_cpp(scalar);
	#endif
}

float Vector3::dot(const Vector3& v) const {
	#ifdef __SSE4_1__
		return dot_sse4(v);
	#elif defined(__SSE__)
		return dot_sse(v);
	#else
		return dot_cpp(v);
	#endif
}

Vector3 Vector3::cross(const Vector3& v) const {
	#ifdef __SSE4_1__
		return cross_sse4(v);
	#elif defined(__SSE__)
		return cross_sse(v);
	#else
		return cross_cpp(v);
	#endif
}

std::ostream& operator<<(std::ostream& os, const Vector3& v) {
	return os << "(" << RED << v.x << RESET << ", " << GRN << v.y << RESET << ", " << BLU << v.z << RESET << ")";
}

// Для умножения скаляр * Vector3
inline Vector3 operator*(float scalar, const Vector3& v) {
	return v * scalar;
}
