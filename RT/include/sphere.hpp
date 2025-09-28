#pragma once

#include "shape.hpp"

#define SPHERE_GEN 2

class Sphere : public Shape
{
private:
public:
	float radius;

	Sphere();
	~Sphere();

	bool build();
};
