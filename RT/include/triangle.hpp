#pragma once

#include "vector3.hpp"

class Triangle
{
private:
public:
	Vector3* p_v1;
	Vector3* p_v2;
	Vector3* p_v3;

	Vector3* p_nv1;
	Vector3* p_nv2;
	Vector3* p_nv3;

	Triangle();
	~Triangle();
};
