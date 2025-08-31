#pragma once

#include "vector3.hpp"
#include "vector4.hpp"
#include "quaternion.hpp"
#include "matrix4.hpp"

namespace Math {
	inline Quaternion fromAxisAngle(const Vector3& axis, float angleRad) {
		Vector3 n = axis.normalize();
		float half = angleRad * 0.5f;
		float s = std::sin(half);
		return Quaternion(std::cos(half), n.x * s, n.y * s, n.z * s);
	}

	inline Matrix4 translate(const Vector3& t) {
		Matrix4 m(1.f);
		m.m4[12] = t.x;
		m.m4[13] = t.y;
		m.m4[14] = t.z;
		return m;
	}

	inline Matrix4 scale(const Vector3& s) {
		Matrix4 m(1.f);
		m.m4[0] = s.x;
		m.m4[5] = s.y;
		m.m4[10] = s.z;
		return m;
	}

	inline Matrix4 rotate(const Vector3& axis, float angleRad) {
		Vector3 n = axis.normalize();
		float c = std::cos(angleRad);
		float s = std::sin(angleRad);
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

	inline Matrix4 perspective(float fovRad, float aspect, float znear, float zfar) {
		float f = 1.f / std::tan(fovRad * 0.5f);
		Matrix4 m;
		m.m4[0] = f / aspect;
		m.m4[5] = f;
		m.m4[10] = (zfar + znear) / (znear - zfar);
		m.m4[11] = -1.f;
		m.m4[14] = (2.f * zfar * znear) / (znear - zfar);
		return m;
	}

	inline Matrix4 lookAt(const Vector3& eye, const Vector3& center, const Vector3& up) {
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
