#pragma once

#include "logger.hpp"
#include "GLSL/glsl.hpp"
#include "graphics.hpp"
#include "basis.hpp"
#include "material.hpp"
#include "color.hpp"

#define STEP 0.2f // size of step in wasd
#define SIZE_STEP 0.2f

// 2° in RAD
#define ANGLE_STEP 0.03490658503988659f

// 0°30' in RAD
#define ANGLE_YAW_PITCH_ROLL 0.008726646259971648f

/*
Flags:
DRAW_VERTEX - draw object's verteces
DRAW_TRIANGLE - draw object's triangles (suspend DRAW_VERTEX)
DRAW_NORMAL - draw object's verteces' nornals
DRAW_BASIS - draw object's basis
DRAW_BVH - draw BVH boxes
CHANGED - basis of this object was changed
*/
// #define DRAW_VERTEX		0x0001
#define DRAW_TRIANGLE	0x0001
#define DRAW_NORMAL		0x0002
#define DRAW_BASIS		0x0004
#define DRAW_BLAS		0x0008
#define DRAW_PART_BLAS	0x0010
#define ALL_FLAGS		0xFFFF

enum ObjectType { CAMERA = 0, PLANE = 10, SPHERE_PLANE = 11, CYLINDER_PLANE = 12, CONE_PLANE = 13,
					SPHERE = 20, CYLINDER = 21, CONE = 22, CUBE = 23, PYRAMID = 24,
					ICOSPHERE = 25, CONE_TRUNC= 26, PYRAMID_TRUNC = 27, TORUS = 28, SPHERE_ALT = 29,
					AMBIANCE = 30, DIRECT = 31, PARALLEL = 32, SQUARE_LIGHT = 33, CIRCLE_LIGHT = 34, SPHERE_LIGHT = 35,
					MESH_OBJ = 99 };

class Object
{
private:
	Uint16 flags = DRAW_TRIANGLE;
public:
	const size_t id;
	ObjectType type;
	Basis basis;
	// Basis basis_c;
	// Color color;

	Object(size_t&);
	virtual ~Object();

	HitObject ho;
	size_t materialIdx;
	std::vector<size_t> materialIndices;

	void setFlag(Uint16);
	void resetFlag(Uint16);
	bool isFlagSet(Uint16);
	bool toggleFlag(Uint16);

	void Rotate(glsl::vec3&, float);
	void Rotate(glsl::quaternion&);

	// void Basis2CameraSpace(const glsl::mat4&);
};
