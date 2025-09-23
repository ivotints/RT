#include <cfloat>
#include "vector4.hpp"
#include "matrix4.hpp"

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

	Vector4 Vector4::mul_sse4_1(const Matrix4& m) const {
		__m128 vec = _mm_set_ps(this->w, this->z, this->y, this->x);

		__m128 col0 = _mm_loadu_ps(&m.m4[ 0]);
		__m128 col1 = _mm_loadu_ps(&m.m4[ 4]);
		__m128 col2 = _mm_loadu_ps(&m.m4[ 8]);
		__m128 col3 = _mm_loadu_ps(&m.m4[12]);

		__m128 r0 = _mm_dp_ps(col0, vec, 0xF1); // x
		__m128 r1 = _mm_dp_ps(col1, vec, 0xF2); // y
		__m128 r2 = _mm_dp_ps(col2, vec, 0xF4); // z
		__m128 r3 = _mm_dp_ps(col3, vec, 0xF8); // w

		__m128 result = _mm_or_ps(_mm_or_ps(r0, r1), _mm_or_ps(r2, r3));

		alignas(16) float out[4];
		_mm_store_ps(out, result);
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

Vector4 Vector4::mul_cpp(const Matrix4& m) const {
	Vector4 result;
	result.x = this->x * m.m4[ 0] + this->y * m.m4[ 1] + this->z * m.m4[ 2] + this->z * m.m4[ 3];
	result.y = this->x * m.m4[ 4] + this->y * m.m4[ 5] + this->z * m.m4[ 6] + this->z * m.m4[ 7];
	result.z = this->x * m.m4[ 8] + this->y * m.m4[ 9] + this->z * m.m4[10] + this->z * m.m4[11];
	result.w = this->x * m.m4[12] + this->y * m.m4[13] + this->z * m.m4[14] + this->z * m.m4[15];
	return result;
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

Vector4 Vector4::operator-() const {
	return Vector4(-x, -y, -z, -w);
}

Vector4 Vector4::operator*(float scalar) const {
	#ifdef SSE4_1
	   	return mul_sse4_1(scalar);
	#else
	   	return mul_cpp(scalar);
	#endif
}

Vector4 Vector4::operator*(Matrix4 m4) const {
	#ifdef SSE4_1
		return mul_sse4_1(m4);
	#else
	   	return mul_cpp(m4);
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
	return (std::fabs(this->x - other.x) < FLT_EPSILON) &&
			(std::fabs(this->y - other.y) < FLT_EPSILON) &&
			(std::fabs(this->z - other.z) < FLT_EPSILON) &&
			(std::fabs(this->w - other.w) < FLT_EPSILON);
}

bool Vector4::operator!=(const Vector4& other) const {
	return !(*this == other);
}

float Vector4::length() const {
	return std::sqrt(dot(*this));
}

Vector4 Vector4::normalize() const {
	float len = length();
	if (len < FLT_EPSILON)
		return Vector4(0.f, 0.f, 0.f, 0.f);
	return (*this) / len;
}

Vector4i Vector4::GetVector4i() {
	float _x = this->x / this->w;
	float _y = this->y / this->w;
	float _z = this->z;
	return Vector4i(static_cast<int>(round(_x)), static_cast<int>(round(_y)), static_cast<int>(round(_z)), static_cast<int>(round(this->w)));
}

std::ostream& operator<<(std::ostream& os, const Vector4& v) {
	return os << "(" << RED << v.x << RESET << ", " << GRN << v.y << RESET << ", " << BLU << v.z << RESET << ", " << YEL << v.w << RESET << ")";
}

// Для умножения скаляр * Vector4
Vector4 operator*(float scalar, const Vector4& v) {
	return v * scalar;
}

