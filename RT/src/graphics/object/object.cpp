#include "object.hpp"
#include "matrix4.hpp"
#include "quaternion.hpp"

Object::Object()
{
}

Object::~Object()
{
}

Object* Object::getPtr() {
	return this;
}


void Object::setFlag(Uint16 flag) {
	this->flags |= flag;	// Устанавливаем биты
}

void Object::resetFlag(Uint16 flag) {
	this->flags &= ~flag;	// Сбрасываем биты
}

bool Object::isFlagSet(Uint16 flag) {
	return (this->flags & flag) != 0;	// Проверяем биты
}

bool Object::toggleFlag(Uint16 flag) {
	this->flags ^= flag;	// Переключаем биты
	return (this->flags & flag) != 0;
}

void Object::Rotate(Vector4 v, float angle) {
	Quaternion q;
	q = q.fromAxisAngle(v, angle);
	float len[3] = {this->basis.i.length(), this->basis.j.length(), this->basis.k.length()};
	this->basis.i = q.rotate(basis.i);
	this->basis.j = q.rotate(basis.j);
	this->basis.k = q.rotate(basis.k);
	this->basis.i.normalize()*len[0];
	this->basis.j.normalize()*len[1];
	this->basis.k.normalize()*len[2];
	this->flags = this->flags | CHANGED;
}

void Object::RotateX(float angle) {
	this->Rotate(Vector4(1.f, 0.f, 0.f, 0.f), angle);
}

void Object::RotateY(float angle) {
	this->Rotate(Vector4(0.f, 1.f, 0.f, 0.f), angle);
}

void Object::RotateZ(float angle) {
	this->Rotate(Vector4(0.f, 0.f, 1.f, 0.f), angle);
}

void Object::Basis2CameraSpace(Matrix4& view_matrix) {
	this->basis_c.coord = this->basis.coord * view_matrix;
}
