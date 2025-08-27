#include "vector3.hpp"

Vector3::Vector3() : x(0.f), y(0.f), z(0.f) {}
Vector3::Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
Vector3::~Vector3() {}

#ifdef SSE4_1
	Vector3 Vector3::add_sse4_1(const Vector3& v) const {
		__m128 a = _mm_set_ps(0.0f, z, y, x);
		__m128 b = _mm_set_ps(0.0f, v.z, v.y, v.x);
		__m128 r = _mm_add_ps(a, b);

		union { __m128 m; float f[4]; } u;
		u.m = r;
		return Vector3(u.f[0], u.f[1], u.f[2]);
	}

	Vector3 Vector3::sub_sse4_1(const Vector3& v) const {
		__m128 a = _mm_set_ps(0, z, y, x);
		__m128 b = _mm_set_ps(0, v.z, v.y, v.x);
		__m128 r = _mm_sub_ps(a, b);

		union { __m128 m; float f[4]; } u;
		u.m = r;
		return Vector3(u.f[0], u.f[1], u.f[2]);
	}

	Vector3 Vector3::mul_sse4_1(float scalar) const {
		__m128 a = _mm_set_ps(0, z, y, x);
		__m128 s = _mm_set1_ps(scalar);
		__m128 r = _mm_mul_ps(a, s);

		union { __m128 m; float f[4]; } u;
		u.m = r;
		return Vector3(u.f[0], u.f[1], u.f[2]);
	}

	Vector3 Vector3::div_sse4_1(float scalar) const {
		__m128 a = _mm_set_ps(0, z, y, x);
		__m128 s = _mm_set1_ps(scalar);
		__m128 r = _mm_div_ps(a, s);

		union { __m128 m; float f[4]; } u;
		u.m = r;
		return Vector3(u.f[0], u.f[1], u.f[2]);
	}

	float Vector3::dot_sse4_1(const Vector3& v) const {
		__m128 a = _mm_set_ps(0, z, y, x);
		__m128 b = _mm_set_ps(0, v.z, v.y, v.x);
		__m128 dp = _mm_dp_ps(a, b, 0x71);

		return _mm_cvtss_f32(dp);
	}

	Vector3 Vector3::cross_sse4_1(const Vector3& v) const {
		__m128 a = _mm_set_ps(0.0f, z, y, x);
		__m128 b = _mm_set_ps(0.0f, v.z, v.y, v.x);
		const int YZX = _MM_SHUFFLE(3, 0, 2, 1);
		__m128 a_yzx = _mm_shuffle_ps(a, a, YZX);
		__m128 b_yzx = _mm_shuffle_ps(b, b, YZX);

		__m128 c = _mm_sub_ps(								
			_mm_mul_ps(a, b_yzx),
			_mm_mul_ps(a_yzx, b)
		);
		__m128 c_yzx = _mm_shuffle_ps(c, c, YZX);

		union { __m128 m; float f[4]; } u;
		u.m = c_yzx;
		return Vector3(u.f[0], u.f[1], u.f[2]);
	}

// #elif defined(AVX2)
// 	Vector3 Vector3::add_avx2(const Vector3& v) const {
// 		__m128 a = _mm_set_ps(0.0f, z, y, x);
// 		__m128 b = _mm_set_ps(0.0f, v.z, v.y, v.x);
// 		__m128 r = _mm_add_ps(a, b);

// 		union { __m128 m; float f[4]; } u;
// 		u.m = r;
// 		return Vector3(u.f[0], u.f[1], u.f[2]);
// 	}

// 	Vector3 Vector3::sub_avx2(const Vector3& v) const {
// 		__m128 a = _mm_set_ps(0.0f, z, y, x);
// 		__m128 b = _mm_set_ps(0.0f, v.z, v.y, v.x);
// 		__m128 r = _mm_sub_ps(a, b);

// 		union { __m128 m; float f[4]; } u;
// 		u.m = r;
// 		return Vector3(u.f[0], u.f[1], u.f[2]);
// 	}

// 	Vector3 Vector3::mul_avx2(float scalar) const {
// 		__m128 a = _mm_set_ps(0, z, y, x);
// 		__m128 s = _mm_set1_ps(scalar);
// 		__m128 r = _mm_mul_ps(a, s);

// 		union { __m128 m; float f[4]; } u;
// 		u.m = r;
// 		return Vector3(u.f[0], u.f[1], u.f[2]);
// 	}

// 	Vector3 Vector3::div_avx2(float scalar) const {
// 		__m128 a = _mm_set_ps(0, z, y, x);
// 		__m128 s = _mm_set1_ps(scalar);
// 		__m128 r = _mm_div_ps(a, s);

// 		union { __m128 m; float f[4]; } u;
// 		u.m = r;
// 		return Vector3(u.f[0], u.f[1], u.f[2]);
// 	}

// 	float Vector3::dot_avx2(const Vector3& v) const {
// 		__m128 a = _mm_set_ps(0.0f, z, y, x);
// 		__m128 b = _mm_set_ps(0.0f, v.z, v.y, v.x);
// 		__m128 dp = _mm_dp_ps(a, b, 0x71);

// 		return _mm_cvtss_f32(dp);
// 	}

// 	Vector3 Vector3::cross_avx2(const Vector3& v) const {
// 		__m128 a = _mm_set_ps(0.0f, z, y, x);
// 		__m128 b = _mm_set_ps(0.0f, v.z, v.y, v.x);
// 		const int YZX = _MM_SHUFFLE(3, 0, 2, 1);
// 		__m128 a_yzx = _mm_shuffle_ps(a, a, YZX);
// 		__m128 b_yzx = _mm_shuffle_ps(b, b, YZX);

// 		__m128 c = _mm_sub_ps(								
// 			_mm_mul_ps(a, b_yzx),
// 			_mm_mul_ps(a_yzx, b)
// 		);
// 		__m128 c_yzx = _mm_shuffle_ps(c, c, YZX);

// 		union { __m128 m; float f[4]; } u;
// 		u.m = c_yzx;
// 		return Vector3(u.f[0], u.f[1], u.f[2]);
// 	}

#else
	Vector3 Vector3::add_cpp(const Vector3& v) const {
		return Vector3(x + v.x, y + v.y, z + v.z);
	}

	Vector3 Vector3::sub_cpp(const Vector3& v) const {
		return Vector3(x - v.x, y - v.y, z - v.z);
	}

	Vector3 Vector3::mul_cpp(float scalar) const {
		return Vector3(x * scalar, y * scalar, z * scalar);
	}

	Vector3 Vector3::div_cpp(float scalar) const {
		return Vector3(x / scalar, y / scalar, z / scalar);
	}

	float Vector3::dot_cpp(const Vector3& v) const {
		return x * v.x + y * v.y + z * v.z;
	}

	Vector3 Vector3::cross_cpp(const Vector3& v) const {
		return Vector3{y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x};
	}

#endif

Vector3 Vector3::operator+(const Vector3& v) const {
	#ifdef SSE4_1
		return add_sse4_1(v);
	// #elif defined(AVX2)
	// 	return add_avx2(v);
	#else
	   	return add_cpp(v);
	#endif
}

Vector3 Vector3::operator-(const Vector3& v) const {
	#ifdef SSE4_1
	   	return sub_sse4_1(v);
	// #elif defined(AVX2)
	// 	return sub_avx2(v);
	#else
	   	return sub_cpp(v);
	#endif
}

Vector3 Vector3::operator*(float scalar) const {
	#ifdef SSE4_1
	   	return mul_sse4_1(scalar);
	// #elif defined(AVX2)
	//    	return mul_avx2(scalar);
	#else
	   	return mul_cpp(scalar);
	#endif
}

Vector3 Vector3::operator/(float scalar) const {
	#ifdef SSE4_1
	   	return div_sse4_1(scalar);
	// #elif defined(AVX2)
	//    	return div_avx2(scalar);
	#else
	   	return div_cpp(scalar);
	#endif
}

float Vector3::dot(const Vector3& v) const {
	#ifdef SSE4_1
	   	return dot_sse4_1(v);
	// #elif defined(AVX2)
	//    	return dot_avx2(v);
	#else
	   	return dot_cpp(v);
	#endif
}

Vector3 Vector3::cross(const Vector3& v) const {
	#ifdef SSE4_1
	   	return cross_sse4_1(v);
	// #elif defined(AVX2)
	//    	return cross_avx2(v);
	#else
	   	return cross_cpp(v);
	#endif
}

float Vector3::length() const {
	return std::sqrt(dot(*this));
}

Vector3 Vector3::normalize() const {
	float len = length();
	if (len == 0) return Vector3(0,0,0);
	return (*this) / len;
}

std::ostream& operator<<(std::ostream& os, const Vector3& v) {
	return os << "(" << RED << v.x << RESET << ", " << GRN << v.y << RESET << ", " << BLU << v.z << RESET << ")";
}

// Для умножения скаляр * Vector3
inline Vector3 operator*(float scalar, const Vector3& v) {
	return v * scalar;
}
