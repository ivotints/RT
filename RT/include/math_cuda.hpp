#pragma once

#include "vector3.hpp"
#include "vector4.hpp"
#include "quaternion.hpp"
#include "matrix4.hpp"
#include "cuda_simd.hpp"

namespace MathCuda {

	// ======== QUATERNION HELPERS ========
	CUDA_HOST CUDA_DEVICE inline Quaternion fromAxisAngle(const Vector3& axis, float angleRad) {
		Vector3 n = axis.normalize();
		float half = angleRad * 0.5f;
		float s = __sinf(half);
		return Quaternion(__cosf(half), n.x * s, n.y * s, n.z * s);
	}

	// CUDA_HOST CUDA_DEVICE inline Quaternion slerp(const Quaternion& a, const Quaternion& b, float t) {
	// 	float dot = a.w*b.w + a.x*b.x + a.y*b.y + a.z*b.z;
	// 	Quaternion bb = b;

	// 	if (dot < 0.f) {
	// 		dot = -dot;
	// 		bb = Quaternion(-b.w, -b.x, -b.y, -b.z);
	// 	}

	// 	if (dot > 0.9995f) {
	// 		return Quaternion(
	// 			a.w + t*(bb.w - a.w),
	// 			a.x + t*(bb.x - a.x),
	// 			a.y + t*(bb.y - a.y),
	// 			a.z + t*(bb.z - a.z)
	// 		).normalize();
	// 	}

	// 	float theta = acosf(dot);
	// 	float s1 = __sinf((1.f - t) * theta);
	// 	float s2 = __sinf(t * theta);
	// 	float sInv = 1.f / __sinf(theta);

	// 	return Quaternion(
	// 		(a.w * s1 + bb.w * s2) * sInv,
	// 		(a.x * s1 + bb.x * s2) * sInv,
	// 		(a.y * s1 + bb.y * s2) * sInv,
	// 		(a.z * s1 + bb.z * s2) * sInv
	// 	);
	// }


	// ======== MATRIX4 HELPERS ========
	CUDA_HOST CUDA_DEVICE inline Matrix4 translate(const Vector3& t) {
		Matrix4 m(1.f);
		m.m4[12] = t.x;
		m.m4[13] = t.y;
		m.m4[14] = t.z;
		return m;
	}

	CUDA_HOST CUDA_DEVICE inline Matrix4 scale(const Vector3& s) {
		Matrix4 m(1.f);
		m.m4[0] = s.x;
		m.m4[5] = s.y;
		m.m4[10] = s.z;
		return m;
	}

	CUDA_HOST CUDA_DEVICE inline Matrix4 rotate(const Vector3& axis, float angleRad) {
		Vector3 n = axis.normalize();
		float c = __cosf(angleRad);
		float s = __sinf(angleRad);
		float ic = 1.f - c;

		Matrix4 m(1.f);
		m.m4[0] = c + n.x*n.x*ic;
		m.m4[1] = n.x*n.y*ic + n.z*s;
		m.m4[2] = n.x*n.z*ic - n.y*s;

		m.m4[4] = n.y*n.x*ic - n.z*s;
		m.m4[5] = c + n.y*n.y*ic;
		m.m4[6] = n.y*n.z*ic + n.x*s;

		m.m4[8] = n.z*n.x*ic + n.y*s;
		m.m4[9] = n.z*n.y*ic - n.x*s;
		m.m4[10] = c + n.z*n.z*ic;

		return m;
	}

	CUDA_HOST CUDA_DEVICE inline Matrix4 perspective(float fovRad, float aspect, float znear, float zfar) {
		float f = 1.f / __tanf(fovRad * 0.5f);
		Matrix4 m;
		m.m4[0] = f / aspect;
		m.m4[5] = f;
		m.m4[10] = (zfar + znear) / (znear - zfar);
		m.m4[11] = -1.f;
		m.m4[14] = (2.f * zfar * znear) / (znear - zfar);
		return m;
	}

	CUDA_HOST CUDA_DEVICE inline Matrix4 lookAt(const Vector3& eye, const Vector3& center, const Vector3& up) {
		Vector3 f = (center - eye).normalize();
		Vector3 s = f.cross(up).normalize();
		Vector3 u = s.cross(f);

		Matrix4 m(1.f);
		m.m4[0] = s.x;  m.m4[4] = s.y;  m.m4[8]  = s.z;
		m.m4[1] = u.x;  m.m4[5] = u.y;  m.m4[9]  = u.z;
		m.m4[2] = -f.x; m.m4[6] = -f.y; m.m4[10] = -f.z;

		m.m4[12] = -s.dot(eye);
		m.m4[13] = -u.dot(eye);
		m.m4[14] = f.dot(eye);

		return m;
	}
}
