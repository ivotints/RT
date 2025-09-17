#include "plane.hpp"

Plane::Plane()
{
	this->type = ObjectType::PLANE;
}

Plane::~Plane()
{}

bool Plane::build() {
	return true;
}
