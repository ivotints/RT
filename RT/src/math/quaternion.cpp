#include "quaternion.hpp"

// Создать кватернион из оси и угла (в радианах)
Quaternion Quaternion::fromAxisAngleRad(const Vector3& axis, float angleRad) {
	float halfAngle = angleRad * 0.5f;
	float s = std::sin(halfAngle);
	Vector3 v = axis * s;
	Quaternion res = Quaternion(std::cos(halfAngle), v.x, v.y, v.z);
	return res;
}

Quaternion Quaternion::fromAxisAngleRad(const Vector4& axis, float angleRad) {
	float halfAngle = angleRad * 0.5f;
	float s = std::sin(halfAngle);
	Vector3 v = axis.getVector3() * s;
	Quaternion res = Quaternion(std::cos(halfAngle), v.x, v.y, v.z);
	return res;
}

inline float Deg2Rad(float angle) {
	return angle * (M_PI / 180.f);
}

Quaternion Quaternion::fromAxisAngle(const Vector3& axis, float angle) {
	return (fromAxisAngleRad(axis, Deg2Rad(angle)));
}

Quaternion Quaternion::fromAxisAngle(const Vector4& axis, float angle) {
	return (fromAxisAngleRad(axis, Deg2Rad(angle)));
}

// Нормализация
Quaternion Quaternion::normalize() const {
	#ifdef SSE4_1
		const __m128 a = _mm_set_ps(z, y, x, w);

		const __m128 dot = _mm_dp_ps(a, a, 0xF1);
		const __m128 len = _mm_sqrt_ps(dot);
		const __m128 invLen = _mm_div_ps(_mm_set1_ps(1.f), len);
		const __m128 r = _mm_mul_ps(a, invLen);

		alignas(16) float out[4];
		_mm_storeu_ps(out, r);
		return Quaternion(out[0], out[1], out[2], out[3]);
	#else
	   	float len = std::sqrt(w * w + x * x + y * y + z * z);
		return Quaternion(w / len, x / len, y / len, z / len);
	#endif
}

// Умножение кватернионов (композиция вращений)
Quaternion Quaternion::operator*(const Quaternion& q) const {
	#ifdef SSE4_1
		const __m128 a = _mm_set_ps(z, y, x, w);

		const __m128 bw = _mm_set_ps(-q.z, -q.y, -q.x,  q.w);
		const __m128 bx = _mm_set_ps(-q.y,  q.z,  q.w,  q.x);
		const __m128 by = _mm_set_ps(q.x,  q.w, -q.z,  q.y);
		const __m128 bz = _mm_set_ps(q.w, -q.x,  q.y,  q.z);

		float _w = _mm_cvtss_f32(_mm_dp_ps(a, bw, 0xF1));
		float _x = _mm_cvtss_f32(_mm_dp_ps(a, bx, 0xF1));
		float _y = _mm_cvtss_f32(_mm_dp_ps(a, by, 0xF1));
		float _z = _mm_cvtss_f32(_mm_dp_ps(a, bz, 0xF1));
		return Quaternion(_w, _x, _y, _z);
	#else
		return Quaternion(
			w * q.w - x * q.x - y * q.y - z * q.z,
			w * q.x + x * q.w + y * q.z - z * q.y,
			w * q.y - x * q.z + y * q.w + z * q.x,
			w * q.z + x * q.y - y * q.x + z * q.w
		);
	#endif
}

Quaternion Quaternion::operator/(float scalar) const {
	#ifdef SSE4_1
		const __m128 a = _mm_set_ps(z, y, x, w);
		const __m128 invs = _mm_set1_ps(1.f / scalar);
		const __m128 r = _mm_mul_ps(a, invs);

		alignas(16) float out[4];
		_mm_storeu_ps(out, r);
		return Quaternion(out[0], out[1], out[2], out[3]);
	#else
	   	return Quaternion(w / scalar, x / scalar, y / scalar, z / scalar);
	#endif
}

/*
// Optional: faster (approximate) normalize using rsqrt + one NR refinement
	inline Quaternion normalize_fast() const noexcept {
#ifdef __SSE4_1__
		const __m128 a = _mm_set_ps(z, y, x, w);
		const __m128 dot = _mm_dp_ps(a, a, 0xF1);

		// invLen ≈ rsqrt(dot)
		__m128 invLen = _mm_rsqrt_ps(dot);

		// One Newton–Raphson step to improve accuracy:
		// invLen <- invLen * (1.5 - 0.5 * dot * invLen^2)
		const __m128 half = _mm_set1_ps(0.5f);
		const __m128 three = _mm_set1_ps(3.0f);
		const __m128 invLen2 = _mm_mul_ps(invLen, invLen);
		const __m128 term = _mm_mul_ps(_mm_mul_ps(dot, invLen2), half);
		invLen = _mm_mul_ps(invLen, _mm_sub_ps(three, term)); // (approx) 1/sqrt(dot) * 2? (rsqrt NR form)

		const __m128 r = _mm_mul_ps(a, invLen);

		alignas(16) float out[4];
		_mm_storeu_ps(out, r);
		return Quaternion(out[0], out[1], out[2], out[3]);
#else
		return normalize();
#endif
	}
};
*/

// Поворот вектора с помощью кватерниона (v′=v+2w(q×v)+2(q×(q×v)))
Vector3 Quaternion::rotate(const Vector3& v) const {
	// q = (w, x, y, z)
	Vector3 qv(x, y, z);
	// t = 2 * (qv × v)
	Vector3 t = 2.f * qv.cross(v);
	// v' = v + w * t + qv × t
	return v + w * t + qv.cross(t);

	// // old variant (v′=q(0,v)q−1)
	// Quaternion qv(0, v.x, v.y, v.z);
	// Quaternion qConj(w, -x, -y, -z);
	// Quaternion res = (*this) * qv * qConj;
	// return Vector3(res.x, res.y, res.z);
}

Vector4 Quaternion::rotate(const Vector4& v) const {
	Vector3 tmp_v = v.getVector3();
	Vector3 qv(x, y, z);
	Vector3 t = 2.f * qv.cross(tmp_v);
	tmp_v = tmp_v + w * t + qv.cross(t);
	return tmp_v.getVector4_Direction();
}