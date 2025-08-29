#pragma once
#include <cmath>
#include <string>

class VertexTexture
{
private:
public:
	alignas(16) float   u = NAN;
	alignas(16) float   v = 0.f;
	alignas(16) float   w = 0.f;

	VertexTexture();
	VertexTexture(float, float = 0.f, float = 0.f);
	VertexTexture(const VertexTexture &);
	virtual ~VertexTexture();

	VertexTexture &operator=(const VertexTexture &);

	void setCoordinate(float, float, float);
};

std::ostream &operator<<(std::ostream &, const VertexTexture &);