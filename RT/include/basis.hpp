#pragma once

#include "GLSL/glsl.hpp"
#include "graphics.hpp"

class Basis
{
private:
public:
	glsl::vec3 coord = {0.f, 0.f, 0.f};
	glsl::vec3 i = {1.f, 0.f, 0.f};
	glsl::vec3 j = {0.f, 1.f, 0.f};
	glsl::vec3 k = {0.f, 0.f, 1.f};

	Basis();
	Basis(float, float, float);
	Basis(glsl::vec3&);
	Basis(glsl::vec3);
	Basis(float, float, float, glsl::vec3&);
	virtual ~Basis();

	void CreateFromUp(const glsl::vec3&);
	void CreateFromForward(const glsl::vec3&);
};

std::ostream&	operator<<(std::ostream& out, const Basis& basis);