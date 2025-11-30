#pragma once

#include "GLSL/glsl.hpp"
#include "graphics.hpp"

class Basis
{
private:
public:
	glsl::vec4 coord = {0.f, 0.f, 0.f, 1.f};
	glsl::vec4 i = {1.f, 0.f, 0.f, 0.f};
	glsl::vec4 j = {0.f, 1.f, 0.f, 0.f};
	glsl::vec4 k = {0.f, 0.f, 1.f, 0.f};

	Basis();
	Basis(float, float, float);
	Basis(glsl::vec4&);
	Basis(glsl::vec4);
	Basis(float, float, float, glsl::vec4&);
	~Basis();

	void CreateFromUp(const glsl::vec4&);
	void CreateFromForward(const glsl::vec4&);
};

std::ostream&	operator<<(std::ostream& out, const Basis& basis);