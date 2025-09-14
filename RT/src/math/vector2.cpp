#include "vector2.hpp"

void Vector2::set(float _x, float _y) {
	this->x = _x;
	this->y = _y;
}

#ifdef SSE4_1
	Vector2 Vector2::add_sse4_1(const Vector2& v) const {
		__m128 a = _mm_set_ps(0.f, 0.f, y, x);
		__m128 b = _mm_set_ps(0.f, 0.f, v.y, v.x);
		__m128 r = _mm_add_ps(a, b);


		alignas(16) float out[4];
		_mm_storeu_ps(out, r);
		return Vector2(out[0], out[1]);
	}

	Vector2 Vector2::sub_sse4_1(const Vector2& v) const {
		__m128 a = _mm_set_ps(0.f, 0.f, y, x);
		__m128 b = _mm_set_ps(0.f, 0.f, v.y, v.x);
		__m128 r = _mm_sub_ps(a, b);

		alignas(16) float out[4];
		_mm_storeu_ps(out, r);
		return Vector2(out[0], out[1]);
	}

	Vector2 Vector2::mul_sse4_1(float scalar) const {
		__m128 a = _mm_set_ps(0.f, 0.f, y, x);
		__m128 s = _mm_set1_ps(scalar);
		__m128 r = _mm_mul_ps(a, s);

		alignas(16) float out[4];
		_mm_storeu_ps(out, r);
		return Vector2(out[0], out[1]);
	}

	Vector2 Vector2::div_sse4_1(float scalar) const {
		__m128 a = _mm_set_ps(0.f, 0.f, y, x);
		__m128 s = _mm_set1_ps(scalar);
		__m128 r = _mm_div_ps(a, s);

		alignas(16) float out[4];
		_mm_storeu_ps(out, r);
		return Vector2(out[0], out[1]);
	}

	float Vector2::dot_sse4_1(const Vector2& v) const {
		__m128 a = _mm_set_ps(0.f, 0.f, y, x);
		__m128 b = _mm_set_ps(0.f, 0.f, v.y, v.x);
		__m128 r = _mm_dp_ps(a, b, 0x71);

		return _mm_cvtss_f32(r);
	}
#endif

Vector2 Vector2::add_cpp(const Vector2& v) const {
	return Vector2(x + v.x, y + v.y);
}

Vector2 Vector2::sub_cpp(const Vector2& v) const {
	return Vector2(x - v.x, y - v.y);
}

Vector2 Vector2::mul_cpp(float scalar) const {
	return Vector2(x * scalar, y * scalar);
}

Vector2 Vector2::div_cpp(float scalar) const {
	return Vector2(x / scalar, y / scalar);
}

float Vector2::dot_cpp(const Vector2& v) const {
	return x * v.x + y * v.y;
}

Vector2 Vector2::operator+(const Vector2& v) const {
	#ifdef SSE4_1
		return add_sse4_1(v);
	#else
	   	return add_cpp(v);
	#endif
}

Vector2 Vector2::operator-(const Vector2& v) const {
	#ifdef SSE4_1
	   	return sub_sse4_1(v);
	#else
	   	return sub_cpp(v);
	#endif
}

Vector2 Vector2::operator*(float scalar) const {
	#ifdef SSE4_1
	   	return mul_sse4_1(scalar);
	#else
	   	return mul_cpp(scalar);
	#endif
}

Vector2 Vector2::operator/(float scalar) const {
	#ifdef SSE4_1
	   	return div_sse4_1(scalar);
	#else
	   	return div_cpp(scalar);
	#endif
}

float Vector2::dot(const Vector2& v) const {
	#ifdef SSE4_1
	   	return dot_sse4_1(v);
	#else
	   	return dot_cpp(v);
	#endif
}

float Vector2::length() const {
	return std::sqrt(dot(*this));
}

Vector2 Vector2::normalize() const {
	float len = length();
	if (len == 0.f) return Vector2(0.f, 0.f);
	return (*this) / len;
}

std::ostream& operator<<(std::ostream& os, const Vector2& v) {
	return os << "(" << RED << v.x << RESET << ", " << GRN << v.y << RESET << ")";
}

// Для умножения скаляр * Vector2
Vector2 operator*(float scalar, const Vector2& v) {
	return v * scalar;
}
