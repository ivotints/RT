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
	this->CreateFromUp(v);
}

Basis::Basis(Vector4 v)
{
	this->CreateFromUp(v);
}

Basis::Basis(Vector4& v, float _x, float _y, float _z) {
	this->CreateFromUp(v);
	coord.x = _x;
	coord.y = _y;
	coord.z = _z;
}

Basis::~Basis()
{}

// Объект: задаём вверх (ось j)
void Basis::CreateFromUp(const Vector4& up) {
	if (up.length() <= FLT_EPSILON) {
		this->i.set(1.f, 0.f, 0.f, 0.f);
		this->j.set(0.f, 1.f, 0.f, 0.f);
		this->k.set(0.f, 0.f, 1.f, 0.f);
		return;
	}

	Vector3 jv = up.getVector3().normalize();

	// Выбираем хелпер, чтобы не был коллинеарен j
	Vector3 helper = (std::fabs(jv.y) < 0.9f)
		? Vector3(0.f, 1.f, 0.f)
		: Vector3(1.f, 0.f, 0.f);

	Vector3 iv = helper.cross(jv).normalize();
	Vector3 kv = jv.cross(iv).normalize();

	this->i = iv.getVector4_Direction();
	this->j = jv.getVector4_Direction();
	this->k = kv.getVector4_Direction();
}

// Камера: задаём forward (ось k)
void Basis::CreateFromForward(const Vector4& forward) {
	if (forward.length() <= FLT_EPSILON) {
		this->i.set(1.f, 0.f, 0.f, 0.f);
		this->j.set(0.f, 1.f, 0.f, 0.f);
		this->k.set(0.f, 0.f, 1.f, 0.f);
		return;
	}

	Vector3 kv = forward.getVector3().normalize(); // камера смотрит вдоль +Z
	Vector3 helper = (std::fabs(kv.y) < 0.9f)
		? Vector3(0.f, 1.f, 0.f)
		: Vector3(1.f, 0.f, 0.f);

	Vector3 iv = helper.cross(kv).normalize();
	Vector3 jv = kv.cross(iv).normalize();

	this->i = iv.getVector4_Direction();
	this->j = jv.getVector4_Direction();
	this->k = kv.getVector4_Direction();
}


void Basis::Rotate(Vector4& vec, float angle) {
	(void)vec;
	(void)angle;
}
