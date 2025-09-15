#include <cfloat>
#include "vector4.hpp"

void Vector4::set(float _x, float _y, float _z, float _w) {
	this->x = _x;
	this->y = _y;
	this->z = _z;
	this->w = _w;
}

Vector3 Vector4::getVector3() const {
	return Vector3(this->x, this->y, this->z);
}

#ifdef SSE4_1
		Vector4 Vector4::add_sse4_1(const Vector4& v) const {
		__m128 a = _mm_set_ps(w, z, y, x);
		__m128 b = _mm_set_ps(v.w, v.z, v.y, v.x);
		__m128 r = _mm_add_ps(a, b);
	
		alignas(16) float out[4];
		_mm_storeu_ps(out, r);
		return Vector4(out[0], out[1], out[2], out[3]);
	}

	Vector4 Vector4::sub_sse4_1(const Vector4& v) const {
		__m128 a = _mm_set_ps(w, z, y, x);
		__m128 b = _mm_set_ps(v.w, v.z, v.y, v.x);
		__m128 r = _mm_sub_ps(a, b);
	
		alignas(16) float out[4];
		_mm_storeu_ps(out, r);
		return Vector4(out[0], out[1], out[2], out[3]);
	}

	Vector4 Vector4::mul_sse4_1(float scalar) const {
		__m128 a = _mm_set_ps(w, z, y, x);
		__m128 s = _mm_set1_ps(scalar);
		__m128 r = _mm_mul_ps(a, s);
	
		alignas(16) float out[4];
		_mm_storeu_ps(out, r);
		return Vector4(out[0], out[1], out[2], out[3]);
	}

	Vector4 Vector4::div_sse4_1(float scalar) const {
		__m128 a = _mm_set_ps(w, z, y, x);
		__m128 s = _mm_set1_ps(scalar);
		__m128 r = _mm_div_ps(a, s);
	
		alignas(16) float out[4];
		_mm_storeu_ps(out, r);
		return Vector4(out[0], out[1], out[2], out[3]);
	}

	float Vector4::dot_sse4_1(const Vector4& v) const {
		__m128 a = _mm_set_ps(w, z, y, x);
		__m128 b = _mm_set_ps(v.w, v.z, v.y, v.x);
		__m128 r = _mm_dp_ps(a, b, 0xF1);
		return _mm_cvtss_f32(r);
	}
#endif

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

Vector4 Vector4::operator+(const Vector4& v) const {
	#ifdef SSE4_1
		return add_sse4_1(v);
	#else
	   	return add_cpp(v);
	#endif
}

Vector4 Vector4::operator-(const Vector4& v) const {
	#ifdef SSE4_1
	   	return sub_sse4_1(v);
	#else
	   	return sub_cpp(v);
	#endif
}

Vector4 Vector4::operator*(float scalar) const {
	#ifdef SSE4_1
	   	return mul_sse4_1(scalar);
	#else
	   	return mul_cpp(scalar);
	#endif
}

Vector4 Vector4::operator/(float scalar) const {
	#ifdef SSE4_1
	   	return div_sse4_1(scalar);
	#else
	   	return div_cpp(scalar);
	#endif
}

float Vector4::dot(const Vector4& v) const {
	#ifdef SSE4_1
	   	return dot_sse4_1(v);
	#else
	   	return dot_cpp(v);
	#endif
}

bool Vector4::operator==(const Vector4& other) const {
	if (this->x == other.y && this->x == other.y && this->z == other.z && this->w == other.w)
		return true;
	return false;
}

float Vector4::length() const {
	return std::sqrt(dot(*this));
}

Vector4 Vector4::normalize() const {
	float len = length();
	if (len <= FLT_EPSILON) return Vector4(0.f, 0.f, 0.f, 0.f);
		return (*this) / len;
}

std::ostream& operator<<(std::ostream& os, const Vector4& v) {
	return os << "(" << RED << v.x << RESET << ", " << GRN << v.y << RESET << ", " << BLU << v.z << RESET << ", " << YEL << v.w << RESET << ")";
}

// Для умножения скаляр * Vector4
Vector4 operator*(float scalar, const Vector4& v) {
	return v * scalar;
}
