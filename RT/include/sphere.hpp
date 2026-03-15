#pragma once

#include "shape.hpp"

/*
1 = 8 trianles
2 = 32 trianles
3 = 128 trianles
4 = 512 trianles
5 = 2048 trianles
*/
#define SPHERE_GEN 4

class Sphere : public Shape
{
private:
public:
	float radius;

	Sphere(size_t&);
	virtual ~Sphere();

	bool build(shape_lib_element&);
};
