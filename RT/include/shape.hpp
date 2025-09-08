#pragma once
#include "graphics.hpp"
#include "basis.hpp"

enum ShapeType { PLANE = 0, SPHERE = 1, CYLINDER = 2, CONE = 3, CUBE = 4, PYRAMID = 5, HEMISPHERE = 6 };

class Shape
{
private:
public:
	ShapeType type;
	Basis basis;
	Coordinates coord;
	Coordinates w_coord;
	Coordinates c_coord;

	Shape();
	~Shape();
};
