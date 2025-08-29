#pragma once
#include <cmath>
#include <string>

class Vertex
{
private:
public:
	alignas(16) float   x = NAN;
	alignas(16) float   y = NAN;
	alignas(16) float   z = NAN;
	alignas(16) float   w = NAN;
	Vertex();
	Vertex(float, float, float, float = NAN);
	Vertex(const Vertex &);
	virtual ~Vertex();

	Vertex &operator=(const Vertex &);

	void setCoordinate(float, float, float, float);
};

std::ostream &operator<<(std::ostream &, const Vertex&);