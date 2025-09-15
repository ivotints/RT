#pragma once

#include "vector4.hpp"

class Triangle
{
private:
public:
	Vector4* p_v1;
	Vector4* p_v2;
	Vector4* p_v3;

	Vector4* p_nv1;
	Vector4* p_nv2;
	Vector4* p_nv3;

	Triangle();
	~Triangle();
};
