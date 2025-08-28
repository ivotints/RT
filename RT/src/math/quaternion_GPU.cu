#include "quaternion.hpp"

__device__ __host__ Quaternion::Quaternion() : w(0.f), x(0.f), y(0.f), z(0.f) {}
__device__ __host__ Quaternion::Quaternion(float _w, float _x, float _y, float _z) : w(_w), x(_x), y(_y), z(_z) {}

__device__ __host__ Quaternion Quaternion::mul_cu(const Quaternion& q) const {
	return Quaternion(
		w * q.w - x * q.x - y * q.y - z * q.z,
		w * q.x + x * q.w + y * q.z - z * q.y,
		w * q.y - x * q.z + y * q.w + z * q.x,
		w * q.z + x * q.y - y * q.x + z * q.w
	);
}

__device__ __host__ Vector3 Quaternion::rotate_cu(const Vector3& v) const {
	// // q = (w, x, y, z)
	// Vector3 qv(x, y, z);
	// // t = 2 * (qv × v)
	// Vector3 t = 2.f * qv.cross_cpp(v);
	// // v' = v + w * t + qv × t
	// return v + w * t + qv.cross_cpp(t);
	
	Quaternion qv(0, v.x, v.y, v.z);
	Quaternion qConj(w, -x, -y, -z);
	Quaternion res = this->mul_cu(qv).mul_cu(qConj);
	return Vector3(res.x, res.y, res.z);
}
