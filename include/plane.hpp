#pragma once

#include "shape.hpp"

class Plane : public Shape
{
private:
public:
	glsl::vec2 halfSize = glsl::vec2(50.f, 50.f);

	Plane(size_t&);
	virtual ~Plane();

	bool build(shape_lib_element&);
};
