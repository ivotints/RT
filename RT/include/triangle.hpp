#pragma once

#include "GLSL/glsl.hpp"

class Triangle
{
private:
public:
	glsl::vec4* p_v1;
	glsl::vec4* p_v2;
	glsl::vec4* p_v3;

	glsl::vec4* p_nv1;
	glsl::vec4* p_nv2;
	glsl::vec4* p_nv3;

	Triangle();
	virtual ~Triangle();
};
