#pragma once

#include "graphics.hpp"
#include "vector3.hpp"

class Basis
{
private:
public:
	Vector3 i;
	Vector3 j;
	Vector3 k;
	Vector3 coord;
	Vector3 w_coord;
	Vector3 c_coord;

	Basis();
	Basis(float, float, float);
	Basis(Vector3&);
	Basis(Vector3);
	Basis(Vector3&, float, float, float);
	~Basis();

	void create(Vector3&);
	void rotate(Vector3&, float);
};
