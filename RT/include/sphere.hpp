#pragma once

#include "shape.hpp"

#define SPHERE_GEN 4

class Sphere : public Shape
{
private:
public:
	float radius;

	Sphere();
	virtual ~Sphere();

	bool build();
};
