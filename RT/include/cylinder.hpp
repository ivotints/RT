#pragma once

#include "shape.hpp"

class Cylinder : public Shape
{
private:
public:
	Cylinder();
	virtual ~Cylinder();

	bool build();
};
