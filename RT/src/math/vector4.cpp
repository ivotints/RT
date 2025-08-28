#include "vector4.hpp"

Vector4::Vector4() : x(0.f), y(0.f), z(0.f), w(0.f) {}
Vector4::Vector4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}
Vector4::~Vector4() {}

#ifdef SSE4_1
		Vector4 Vector4::add_sse4_1(const Vector4& v) const {
		__m128 a = _mm_set_ps(w, z, y, x);
		__m128 b = _mm_set_ps(v.w, v.z, v.y, v.x);
		__m128 r = _mm_add_ps(a, b);
		union { __m128 m; float f[4]; } u;
		u.m = r;
		return Vector4(u.f[0], u.f[1], u.f[2], u.f[3]);
	}

	Vector4 Vector4::sub_sse4_1(const Vector4& v) const {
		__m128 a = _mm_set_ps(w, z, y, x);
		__m128 b = _mm_set_ps(v.w, v.z, v.y, v.x);
		__m128 r = _mm_sub_ps(a, b);
		union { __m128 m; float f[4]; } u;
		u.m = r;
		return Vector4(u.f[0], u.f[1], u.f[2], u.f[3]);
	}

	Vector4 Vector4::mul_sse4_1(float scalar) const {
		__m128 a = _mm_set_ps(w, z, y, x);
		__m128 s = _mm_set1_ps(scalar);
		__m128 r = _mm_mul_ps(a, s);
		union { __m128 m; float f[4]; } u;
		u.m = r;
		return Vector4(u.f[0], u.f[1], u.f[2], u.f[3]);
	}

	Vector4 Vector4::div_sse4_1(float scalar) const {
		__m128 a = _mm_set_ps(w, z, y, x);
		__m128 s = _mm_set1_ps(scalar);
		__m128 r = _mm_div_ps(a, s);
		union { __m128 m; float f[4]; } u;
		u.m = r;
		return Vector4(u.f[0], u.f[1], u.f[2], u.f[3]);
	}

	float Vector4::dot_sse4_1(const Vector4& v) const {
		__m128 a = _mm_set_ps(w, z, y, x);
		__m128 b = _mm_set_ps(v.w, v.z, v.y, v.x);
		__m128 dp = _mm_dp_ps(a, b, 0x71);
		return _mm_cvtss_f32(dp);
	}

// #elif defined(AVX2)
		// Vector4 Vector4::add_avx2(const Vector4& v) const {
	// 	__m128 a = _mm_set_ps(w, z, y, x);
	// 	__m128 b = _mm_set_ps(v.w, v.z, v.y, v.x);
	// 	__m128 r = _mm_add_ps(a, b);
	// 	union { __m128 m; float f[4]; } u;
	// 	u.m = r;
	// 	return Vector4(u.f[0], u.f[1], u.f[2], u.f[3]);
	// }

	// Vector4 Vector4::sub_avx2(const Vector4& v) const {
	// 	__m128 a = _mm_set_ps(w, z, y, x);
	// 	__m128 b = _mm_set_ps(v.w, v.z, v.y, v.x);
	// 	__m128 r = _mm_sub_ps(a, b);
	// 	union { __m128 m; float f[4]; } u;
	// 	u.m = r;
	// 	return Vector4(u.f[0], u.f[1], u.f[2], u.f[3]);
	// }

	// Vector4 Vector4::mul_avx2(float scalar) const {
	// 	__m128 a = _mm_set_ps(w, z, y, x);
	// 	__m128 s = _mm_set1_ps(scalar);
	// 	__m128 r = _mm_mul_ps(a, s);
	// 	union { __m128 m; float f[4]; } u;
	// 	u.m = r;
	// 	return Vector4(u.f[0], u.f[1], u.f[2], u.f[3]);
	// }

	// Vector4 Vector4::div_avx2(float scalar) const {
	// 	__m128 a = _mm_set_ps(w, z, y, x);
	// 	__m128 s = _mm_set1_ps(scalar);
	// 	__m128 r = _mm_div_ps(a, s);
	// 	union { __m128 m; float f[4]; } u;
	// 	u.m = r;
	// 	return Vector4(u.f[0], u.f[1], u.f[2], u.f[3]);
	// }

	// float Vector4::dot_avx2(const Vector4& v) const {
	// 	__m128 a = _mm_set_ps(w, z, y, x);
	// 	__m128 b = _mm_set_ps(v.w, v.z, v.y, v.x);
	// 	__m128 dp = _mm_dp_ps(a, b, 0x71);
	// 	return _mm_cvtss_f32(dp);
	// }

#else
	Vector4 Vector4::add_cpp(const Vector4& v) const {
		return Vector4(x + v.x, y + v.y, z + v.z, w + v.w);
	}

	Vector4 Vector4::sub_cpp(const Vector4& v) const {
		return Vector4(x - v.x, y - v.y, z - v.z, w - v.w);
	}

	Vector4 Vector4::mul_cpp(float scalar) const {
		return Vector4(x * scalar, y * scalar, z * scalar, w * scalar);
	}
	
	Vector4 Vector4::div_cpp(float scalar) const {
		return Vector4(x / scalar, y / scalar, z / scalar, w / scalar);
	}

	float Vector4::dot_cpp(const Vector4& v) const {
		return x * v.x + y * v.y + z * v.z + w * v.w;
	}

#endif

Vector4 Vector4::operator+(const Vector4& v) const {
	#ifdef SSE4_1
		return add_sse4_1(v);
	// #elif defined(AVX2)
	// 	return add_avx2(v);
	#else
	   	return add_cpp(v);
	#endif
}

Vector4 Vector4::operator-(const Vector4& v) const {
	#ifdef SSE4_1
	   	return sub_sse4_1(v);
	// #elif defined(AVX2)
	//    	return sub_avx2(v);
	#else
	   	return sub_cpp(v);
	#endif
}

Vector4 Vector4::operator*(float scalar) const {
	#ifdef SSE4_1
	   	return mul_sse4_1(scalar);
	// #elif defined(AVX2)
	//    	return mul_avx2(scalar);
	#else
	   	return mul_cpp(scalar);
	#endif
}

Vector4 Vector4::operator/(float scalar) const {
	#ifdef SSE4_1
	   	return div_sse4_1(scalar);
	// #elif defined(AVX2)
	//    	return div_avx2(scalar);
	#else
	   	return div_cpp(scalar);
	#endif
}

float Vector4::dot(const Vector4& v) const {
	#ifdef SSE4_1
	   	return dot_sse4_1(v);
	// #elif defined(AVX2)
	//    	return dot_avx2(v);
	#else
	   	return dot_cpp(v);
	#endif
}

float Vector4::length() const {
	return std::sqrt(dot(*this));
}

Vector4 Vector4::normalize() const {
	float len = length();
	if (len == 0) return Vector4(0,0,0,0);
		return (*this) / len;
}

std::ostream& operator<<(std::ostream& os, const Vector4& v) {
	return os << "(" << RED << v.x << RESET << ", " << GRN << v.y << RESET << ", " << BLU << v.z << RESET << ", " << YEL << v.w << RESET << ")";
}

// Для умножения скаляр * Vector4
inline Vector4 operator*(float scalar, const Vector4& v) {
	return v * scalar;
}
