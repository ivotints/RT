#include "cylinder.hpp"

Cylinder::Cylinder()
{
	this->type = ObjectType::CYLINDER;
}

Cylinder::~Cylinder()
{}

bool Cylinder::build() {
	return true;
}
