#pragma once

#include "shape.hpp"

class Plane : public Shape
{
private:
public:
	Plane(size_t&);
	virtual ~Plane();

	bool build(shape_lib_element&);
};
