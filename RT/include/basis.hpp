#pragma once

#include "vector3.hpp"

class Basis
{
private:
public:
	Vector3 i;
	Vector3 j;
	Vector3 k;

	Basis();
	~Basis();

	void rotate(Vector3&, float);
	void set_norm(Vector3&);
	
};
