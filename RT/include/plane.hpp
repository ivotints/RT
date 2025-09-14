#pragma once

#include "shape.hpp"

class Plane : public Shape
{
private:
public:
	Plane();
	~Plane();

	bool build();
};
