#pragma once

#include "shape.hpp"

class PrimitiveShape : public Shape
{
private:
public:
	glsl::vec3 scale = glsl::vec3(1.f, 1.f, 1.f);

	PrimitiveShape(size_t&, ObjectType);
	virtual ~PrimitiveShape();

	bool build(shape_lib_element&) override;
};
