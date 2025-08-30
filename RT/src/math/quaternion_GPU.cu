#include "quaternion.hpp"

// CUDA_DEVICE void Quaternion::set_cu(float _w, float _x, float _y, float _z) {
// 	this->w = _w;
// 	this->x = _x;
// 	this->y = _y;
// 	this->z = _z;
// }

__device__ Quaternion Quaternion::mul_cu(const Quaternion& q) const {
		return Quaternion(
		w * q.w - x * q.x - y * q.y - z * q.z,
		w * q.x + x * q.w + y * q.z - z * q.y,
		w * q.y - x * q.z + y * q.w + z * q.x,
		w * q.z + x * q.y - y * q.x + z * q.w
	);

	// r.w = w * q.w - x * q.x - y * q.y - z * q.z;
	// r.x = w * q.x + x * q.w + y * q.z - z * q.y;
	// r.y = w * q.y - x * q.z + y * q.w + z * q.x;
	// r.z = w * q.z + x * q.y - y * q.x + z * q.w;
}

__device__ Vector3 Quaternion::rotate_cu(const Vector3& v) const {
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

	// q1.set_cu(0, v.x, v.y, v.z);
	// q2.set_cu(w, -x, -y, -z);
	// this->mul_cu(q1, q1);
	// q1.mul_cu(q2, q1);
	// r.x = q1.x;
	// r.y = q1.y;
	// r.z = q1.z;
}
