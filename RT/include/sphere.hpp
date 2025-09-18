#pragma once

#include "shape.hpp"

#define SPHERE_GEN 3

class Sphere : public Shape
{
private:
public:
	float radius;

	Sphere();
	~Sphere();

	bool build();
};
