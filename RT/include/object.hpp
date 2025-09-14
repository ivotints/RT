#pragma once

#include "graphics.hpp"
#include "basis.hpp"

#include "material.hpp"

enum ObjectType { CAMERA = 0, PLANE = 10,
					S_SPHERE = 20, S_CYLINDER = 21, S_CONE = 22, S_CUBE = 23, S_PYRAMID = 24, S_HEMISPHERE = 25,
					L_AMBIANCE = 30, L_DIRECT = 31, L_PARALLEL = 32 };

class Object
{
private:
public:
	ObjectType type;
	Basis basis;
	Vector3 coord;
	Vector3 w_coord;
	Vector3 c_coord;
	std::string material_name;
	Material* p_material = NULL;
	RGBA8 color;

	Object();
	virtual ~Object();

	Object* getPtr();
};
