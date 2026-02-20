#include "object.hpp"

Object::Object(size_t& id_) : id(id_)
{
	++id_;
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

void Object::Rotate(glsl::vec3& v, float angle) {
	glsl::quaternion q = glsl::fromAxisAngle(v, angle);
	float len[3] = {glsl::length(this->basis.i), glsl::length(this->basis.j), glsl::length(this->basis.k)};
	this->basis.i = q.rotate(basis.i);
	this->basis.j = q.rotate(basis.j);
	this->basis.k = q.rotate(basis.k);
	this->basis.i = glsl::normalize(basis.i)*len[0];
	this->basis.j = glsl::normalize(basis.j)*len[1];
	this->basis.k = glsl::normalize(basis.k)*len[2];
	Logger::log(DEBUG, "Basis", this->basis);
}

void Object::Rotate(glsl::quaternion& q) {
	float len[3] = {glsl::length(this->basis.i), glsl::length(this->basis.j), glsl::length(this->basis.k)};
	this->basis.i = q.rotate(basis.i);
	this->basis.j = q.rotate(basis.j);
	this->basis.k = q.rotate(basis.k);
	this->basis.i = glsl::normalize(basis.i)*len[0];
	this->basis.j = glsl::normalize(basis.j)*len[1];
	this->basis.k = glsl::normalize(basis.k)*len[2];
	Logger::log(DEBUG, "Basis", this->basis);
}

// void Object::Basis2CameraSpace(const glsl::mat4& view_matrix) {
// 	this->basis_c.coord = view_matrix * glsl::vec4(this->basis.coord, 1.f);
// }
