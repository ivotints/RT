#pragma once

#include "shape.hpp"

class Cylinder : public Shape
{
private:
public:
	Cylinder(size_t&);
	virtual ~Cylinder();

	bool build(shape_lib_element&);
};
