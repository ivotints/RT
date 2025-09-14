#pragma once
#include <cmath>
#include <string>
#include "vector4.hpp"

class alignas(16) Vertex
{
private:
public:
	Vector4	xyzw;

	Vertex();
	Vertex(float, float, float, float = NAN);
	Vertex(const Vertex &);
	~Vertex();

	Vertex &operator=(const Vertex &);

	void setCoordinate(float, float, float, float);
};

std::ostream &operator<<(std::ostream &, const Vertex&);