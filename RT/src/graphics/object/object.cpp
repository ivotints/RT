#include "object.hpp"
#include "matrix4.hpp"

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

void Object::Basis2CameraSpace(Matrix4& view_matrix) {
	this->basis_c.coord = this->basis.coord * view_matrix;
}
