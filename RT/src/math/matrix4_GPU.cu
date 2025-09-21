#include <cmath>
#include "vector4.hpp"
#include "matrix4.hpp"

__device__ Vector4 Matrix4::mul_cu(const Vector4& v) const {
	Vector4 result;
	result.x = this->m4[0] * v.x + this->m4[4] * v.y + this->m4[ 8] * v.z + this->m4[12] * v.w;
	result.y = this->m4[1] * v.x + this->m4[5] * v.y + this->m4[ 9] * v.z + this->m4[13] * v.w;
	result.z = this->m4[2] * v.x + this->m4[6] * v.y + this->m4[10] * v.z + this->m4[14] * v.w;
	result.w = this->m4[3] * v.x + this->m4[7] * v.y + this->m4[11] * v.z + this->m4[15] * v.w;
	return result;
}