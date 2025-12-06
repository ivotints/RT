#pragma once

#include "logger.hpp"
#include "GLSL/glsl.hpp"
#include "graphics.hpp"
#include "basis.hpp"
#include "material.hpp"

#define STEP 5.f
#define ANGLE 2.5f

enum ObjectType { CAMERA = 0, PLANE = 10,
					SPHERE = 20, CYLINDER = 21, CONE = 22, CUBE = 23, PYRAMID = 24, HEMISPHERE = 25, TETRAHEDRON = 26, ICOSAHEDRON = 27,
					AMBIANCE = 30, DIRECT = 31, PARALLEL = 32 };

class Object
{
private:
	Uint16 flags = DRAW_TRIANGLE | CHANGED;
public:
	ObjectType type;
	Basis basis;
	Basis basis_c;
	RGBA8 color;

	Object();
	virtual ~Object();

	Object* getPtr();

	void setFlag(Uint16);
	void resetFlag(Uint16);
	bool isFlagSet(Uint16);
	bool toggleFlag(Uint16);

	void Rotate(glsl::vec3&, float);

	void Basis2CameraSpace(const glsl::mat4&);
};
