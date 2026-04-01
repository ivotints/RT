#pragma once

#include "shape.hpp"

class Cylinder : public Shape
{
private:
public:
	float radius;
	float height;

	Cylinder(size_t&);
	virtual ~Cylinder();

	bool build(shape_lib_element&);
};
