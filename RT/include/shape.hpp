#pragma once
#include <vector>
#include "graphics.hpp"
#include "object.hpp"
#include "vector4.hpp"
#include "vector3.hpp"
#include "vector2.hpp"
#include "matrix4.hpp"

struct alignas(16) Vector3i {
	int x, y, z;
	int pad;

	Vector3i() : x(0), y(0), z(0), pad(0) {}
	Vector3i(int _x, int _y, int _z, int _pad = 0)
		: x(_x), y(_y), z(_z), pad(_pad) {}
};

#define SPHERE_GEN 4

class Shape: public Object
{
private:
	Matrix4 transform;
	bool changed = true;
	bool visible = true;
public:
	std::vector<Vector4> vertices_o;
	std::vector<Vector4> vertices;
	std::vector<Vector4> vertices_w;
	std::vector<Vector4> vertices_c;

	std::vector<Vector3> normals;
	std::vector<Vector3> tangents;
	std::vector<Vector3> bitangent;
	std::vector<Vector2> texCoords;
	std::vector<Vector3i> indices;

	std::string material_name;
	Material* p_material = NULL;

	Shape();
	~Shape();

	virtual bool build() = 0;
	void copyVrtx2Vrtx(std::vector<Vector4>&, std::vector<Vector4>&);
	void setTransform();
	
	bool isChanged();
	void setChanged(bool);
	bool isVisible();
	void setVisible(bool);

	void drawVertices();
};
