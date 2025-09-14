#pragma once
#include <vector>
#include "graphics.hpp"
#include "object.hpp"
#include "vector4.hpp"
#include "vector3.hpp"
#include "vector2.hpp"

class Shape: public Object
{
private:
public:

	std::vector<Vector4> vertexes;
	std::vector<Vector3> normals;
	std::vector<Vector3> tangents;
	std::vector<Vector2> texCoords;

	Shape();
	~Shape();

	virtual bool build() = 0;
};
