#include <cfloat>
#include "basis.hpp"
#include "matrix3.hpp"
#include "quaternion.hpp"

Basis::Basis()
{}

Basis::Basis(float _x, float _y, float _z)
{
	coord.x = _x;
	coord.y = _y;
	coord.z = _z;
}

Basis::Basis(Vector4& v)
{
	this->Create(v);
}

Basis::Basis(Vector4 v)
{
	this->Create(v);
}

Basis::Basis(Vector4& v, float _x, float _y, float _z) {
	this->Create(v);
	coord.x = _x;
	coord.y = _y;
	coord.z = _z;
}

Basis::~Basis()
{}

void Basis::Create(Vector4 v) {
	if (v.length() <= FLT_EPSILON) {
		this->i.set(1.f, 0.f, 0.f, 0.f);
		this->j.set(0.f, 1.f, 0.f, 0.f);
		this->k.set(0.f, 0.f, 1.f, 0.f);
		return;
	}
	Vector3	helper = v.getVector3();
	this->j = helper.normalize().getVector4_Direction();
	helper = (std::fabs(this->j.y) < 0.9f)
		? Vector3(0.f, 1.f, 0.f)
		: Vector3(1.f, 0.f, 0.f);
	this->i = helper.cross(this->j.getVector3()).normalize().getVector4_Direction();
	this->k = this->j.getVector3().cross(this->i.getVector3()).normalize().getVector4_Direction();
}

void Basis::Rotate(Vector4& vec, float angle) {
	(void)vec;
	(void)angle;
}
