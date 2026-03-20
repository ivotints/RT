#pragma once
#include <cmath>
#include <string>
#include "GLSL/glsl.hpp"

class alignas(16) Vertex
{
private:
public:
	glsl::vec4	xyzw;

	Vertex();
	Vertex(float, float, float, float = NAN);
	Vertex(const Vertex &);
	virtual ~Vertex();

	Vertex &operator=(const Vertex &);

	void setCoordinate(float, float, float, float);
};

std::ostream &operator<<(std::ostream &, const Vertex&);