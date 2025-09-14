#pragma once

#include "shape.hpp"

class Sphere : public Shape
{
private:
public:
	float radius = 0.f;

	Sphere();
	~Sphere();

	bool build();
};
