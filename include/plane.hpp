#pragma once

#include "shape.hpp"

class Plane : public Object
{
private:
public:
	Basis basis_w;
	// Material* material = nullptr;

	Plane(size_t&);
	virtual ~Plane();
};
