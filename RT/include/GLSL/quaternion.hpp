#pragma once
#include "GLSL/glsl.hpp"

namespace glsl {
	struct alignas(16) quaternion{
		float x, y, z, w;	
 
		CUDA_DEVICE quaternion() : x(0), y(0), z(0), w(1) {}
		CUDA_DEVICE quaternion(float _w, float _x, float _y, float _z) 
        : x(_x), y(_y), z(_z), w(_w) {}
	
		// CUDA_DEVICE void set(float _w, float _x, float _y, float _z) {
		// 	this->quat = vec4(_x, _y, _z, _w);
		// };

		// CUDA_DEVICE quaternion operator*(const quaternion& q) const {
		// 	#ifdef SSE4_1
		// 		const __m128 a = _mm_set_ps(z, y, x, w);

		// 		const __m128 bw = _mm_set_ps(-q.z, -q.y, -q.x,  q.w);
		// 		const __m128 bx = _mm_set_ps(-q.y,  q.z,  q.w,  q.x);
		// 		const __m128 by = _mm_set_ps(q.x,  q.w, -q.z,  q.y);
		// 		const __m128 bz = _mm_set_ps(q.w, -q.x,  q.y,  q.z);

		// 		float _w = _mm_cvtss_f32(_mm_dp_ps(a, bw, 0xF1));
		// 		float _x = _mm_cvtss_f32(_mm_dp_ps(a, bx, 0xF1));
		// 		float _y = _mm_cvtss_f32(_mm_dp_ps(a, by, 0xF1));
		// 		float _z = _mm_cvtss_f32(_mm_dp_ps(a, bz, 0xF1));
		// 		return quaternion(_w, _x, _y, _z);
		// 	#else
		// 		return quaternion(
		// 			w * q.w - x * q.x - y * q.y - z * q.z,
		// 			w * q.x + x * q.w + y * q.z - z * q.y,
		// 			w * q.y - x * q.z + y * q.w + z * q.x,
		// 			w * q.z + x * q.y - y * q.x + z * q.w
		// 		);
		// 	#endif
		// };
		
		CUDA_DEVICE vec3 rotate(const vec3& v) const {
			vec3 r(x, y, z);
			vec3 t = cross(r, v) * 2.f;
			return v + t * w + cross(r, t);
		};
		
		CUDA_DEVICE vec4 rotate(const vec4& v) const {
			// vec3 _v(v);
			// vec3 r(x, y, z);
			// vec3 t = cross(r, _v) * 2.f;
			// _v = _v + t * w + cross(r, t);
			vec3 _v = rotate(vec3(v));
			return vec4(_v, v.w);
		};
	};

	CUDA_DEVICE quaternion fromAxisAngleRad(const vec3& axis, float angleRad) {
		float halfAngle = angleRad * 0.5f;
		float s = std::sin(halfAngle);
		vec3 v = normalize(axis) * s;
		return quaternion(std::cos(halfAngle), v.x, v.y, v.z);
	};

	CUDA_DEVICE quaternion fromAxisAngleRad(const vec4& axis, float angleRad) {
		return fromAxisAngleRad(vec3(axis), angleRad);
	};
	
	CUDA_DEVICE quaternion fromAxisAngle(const vec3& axis, float angle) {
		return fromAxisAngleRad(axis, radians(angle));
	};
	
	CUDA_DEVICE quaternion fromAxisAngle(const vec4& axis, float angle) {
		return fromAxisAngleRad(vec3(axis), radians(angle));
	};

// 	CUDA_DEVICE quaternion rotateFromTo(vec3 from, vec3 to, vec3 up)
// 	{
// 		from = normalize(from);
// 		to   = normalize(to);

// 		float cosTheta = dot(from, to);

// 		// если почти совпадают — не крутим
// 		if (cosTheta > 0.9999f)
// 			return quaternion();

// 		vec3 axis;

// 		// 180° кейс
// 		if (cosTheta < -0.9999f)
// 		{
// 			axis = normalize(up);   // ВАЖНО: фиксируем ось
// 			return fromAxisAngleRad(axis, M_PI);
// 		}

// 		axis = normalize(cross(from, to));
// 		float angle = acos(cosTheta);

// 		return fromAxisAngleRad(axis, angle);
// 	}
}
