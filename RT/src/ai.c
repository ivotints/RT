#pragma once
#include <cmath>
#include <iostream>

struct Vector3 {
	float x, y, z;

	Vector3() : x(0), y(0), z(0) {}
	Vector3(float x, float y, float z) : x(x), y(y), z(z) {}

	Vector3 operator+(const Vector3& v) const { return {x + v.x, y + v.y, z + v.z}; }
	Vector3 operator-(const Vector3& v) const { return {x - v.x, y - v.y, z - v.z}; }
	Vector3 operator*(float s) const { return {x * s, y * s, z * s}; }
	Vector3 operator/(float s) const { return {x / s, y / s, z / s}; }

	float dot(const Vector3& v) const { return x * v.x + y * v.y + z * v.z; }
	Vector3 cross(const Vector3& v) const {
		return {y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x};
	}

	float length() const { return std::sqrt(x*x + y*y + z*z); }
	Vector3 normalized() const {
		float len = length();
		return len > 0 ? (*this) / len : Vector3();
	}

	friend std::ostream& operator<<(std::ostream& os, const Vector3& v) {
		return os << "(" << v.x << ", " << v.y << ", " << v.z << ")";
	}
};

struct Quaternion {
	float w, x, y, z;

	Quaternion() : w(1), x(0), y(0), z(0) {}
	Quaternion(float w, float x, float y, float z) : w(w), x(x), y(y), z(z) {}

	static Quaternion fromAxisAngle(const Vector3& axis, float angleRad) {
		float half = angleRad * 0.5f;
		float s = std::sin(half);
		return {std::cos(half), axis.x * s, axis.y * s, axis.z * s};
	}

	Quaternion normalized() const {
		float len = std::sqrt(w*w + x*x + y*y + z*z);
		return {w/len, x/len, y/len, z/len};
	}

	Quaternion operator*(const Quaternion& q) const {
		return {
			w*q.w - x*q.x - y*q.y - z*q.z,
			w*q.x + x*q.w + y*q.z - z*q.y,
			w*q.y - x*q.z + y*q.w + z*q.x,
			w*q.z + x*q.y - y*q.x + z*q.w
		};
	}

	Vector3 rotate(const Vector3& v) const {
		Quaternion qv(0, v.x, v.y, v.z);
		Quaternion inv(w, -x, -y, -z);
		Quaternion res = (*this) * qv * inv;
		return {res.x, res.y, res.z};
	}
};

struct Matrix4x4 {
	float m[4][4] = {0};

	static Matrix4x4 identity() {
		Matrix4x4 r;
		for(int i=0; i<4; i++) r.m[i][i] = 1.0f;
		return r;
	}

	static Matrix4x4 fromQuaternion(const Quaternion& q) {
		Matrix4x4 r = identity();
		float xx = q.x * q.x;
		float yy = q.y * q.y;
		float zz = q.z * q.z;
		float xy = q.x * q.y;
		float xz = q.x * q.z;
		float yz = q.y * q.z;
		float wx = q.w * q.x;
		float wy = q.w * q.y;
		float wz = q.w * q.z;

		r.m[0][0] = 1.0f - 2.0f * (yy + zz);
		r.m[0][1] = 2.0f * (xy - wz);
		r.m[0][2] = 2.0f * (xz + wy);

		r.m[1][0] = 2.0f * (xy + wz);
		r.m[1][1] = 1.0f - 2.0f * (xx + zz);
		r.m[1][2] = 2.0f * (yz - wx);

		r.m[2][0] = 2.0f * (xz - wy);
		r.m[2][1] = 2.0f * (yz + wx);
		r.m[2][2] = 1.0f - 2.0f * (xx + yy);

		return r;
	}
};
