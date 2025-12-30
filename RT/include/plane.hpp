#pragma once

#include "shape.hpp"

class Plane : public Shape
{
private:
public:
	Plane();
	virtual ~Plane();

	bool build();
};
