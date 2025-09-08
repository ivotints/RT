#include "basis.hpp"
#include "matrix3.hpp"
#include "quaternion.hpp"

Basis::Basis()
{
	this->i.set(1.f, 0.f, 0.f);
	this->j.set(0.f, 1.f, 0.f);
	this->k.set(0.f, 0.f, 1.f);
	coord.x = 0.f;
	coord.y = 0.f;
	coord.z = 0.f;
	w_coord = c_coord = coord;
}

Basis::Basis(float _x, float _y, float _z)
{
	this->i.set(1.f, 0.f, 0.f);
	this->j.set(0.f, 1.f, 0.f);
	this->k.set(0.f, 0.f, 1.f);
	coord.x = _x;
	coord.y = _y;
	coord.z = _z;
	w_coord = c_coord = coord;
}

Basis::Basis(Vector3& vec)
{
	Vector3	helper;
	Matrix3	m3(1.f);
	Quaternion q;

	if (!vec.length()) {
		this->i.set(1.f, 0.f, 0.f);
		this->j.set(0.f, 1.f, 0.f);
		this->k.set(0.f, 0.f, 1.f);
	} else {
		this->j = vec.normalize();
		helper = (std::fabs(this->j.y) < 0.9f)
			? Vector3(0.f, 1.f, 0.f)
			: Vector3(1.f, 0.f, 0.f);
		this->i = helper.cross(this->j).normalize();
		this->k = this->j.cross(this->i).normalize();
	}

	coord.x = 0.f;
	coord.y = 0.f;
	coord.z = 0.f;
	w_coord = c_coord = coord;
}

Basis::Basis(Vector3& vec, float _x, float _y, float _z) {
	Vector3	helper;
	Matrix3	m3(1.f);
	Quaternion q;

	if (!vec.length()) {
		this->i.set(1.f, 0.f, 0.f);
		this->j.set(0.f, 1.f, 0.f);
		this->k.set(0.f, 0.f, 1.f);
	} else {
		this->j = vec.normalize();
		helper = (std::fabs(this->j.y) < 0.9f)
			? Vector3(0.f, 1.f, 0.f)
			: Vector3(1.f, 0.f, 0.f);
		this->i = helper.cross(this->j).normalize();
		this->k = this->j.cross(this->i).normalize();
	}

	coord.x = _x;
	coord.y = _y;
	coord.z = _z;
	w_coord = c_coord = coord;
}

Basis::~Basis()
{}

void Basis::rotate(Vector3& vec, float angle) {
	(void)vec;
	(void)angle;
}
