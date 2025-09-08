#pragma once

#include "graphics.hpp"
#include "basis.hpp"

enum ObjectType { CAMERA = 0, PLANE = 10,
					S_SPHERE = 20, S_CYLINDER = 21, S_CONE = 22, S_CUBE = 23, S_PYRAMID = 24, S_HEMISPHERE = 25,
					L_AMBIANCE = 30, L_DIRECT = 31, L_PARALLEL = 32 };

class Object
{
private:
public:
	ObjectType type;
	Basis basis;
	Coordinates coord;
	Coordinates w_coord;
	Coordinates c_coord;

	Object();
	virtual ~Object();

	Object* getPtr();
};
