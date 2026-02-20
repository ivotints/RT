#include "cylinder.hpp"

Cylinder::Cylinder(size_t& id_) : Shape(id_)
{
	this->type = ObjectType::CYLINDER;
}

Cylinder::~Cylinder()
{}

bool Cylinder::build() {
	return true;
}
