#include "plane.hpp"

Plane::Plane(size_t& id_) : Shape(id_)
{
	this->type = ObjectType::PLANE;
}

Plane::~Plane()
{}

bool Plane::build(shape_lib_element& sle) {
	(void)sle;
	return true;
}
