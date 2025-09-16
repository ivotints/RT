#pragma once
#include <vector>
#include "graphics.hpp"
#include "object.hpp"
#include "vector4.hpp"
#include "vector3.hpp"
#include "vector2.hpp"
#include "matrix4.hpp"
#include "cuda_simd.hpp"

#define SHAPE_COLOR 0xAFAFAFFF

struct alignas(16) Vector2i {
	int x, y;

	Vector2i() : x(0), y(0) {}
	Vector2i(int _x, int _y)
		: x(_x), y(_y) {}
};

struct alignas(16) Vector3i {
	int x, y, z;
	int pad;

	Vector3i() : x(0), y(0), z(0), pad(0) {}
	Vector3i(int _x, int _y, int _z, int _pad = 0)
		: x(_x), y(_y), z(_z), pad(_pad) {}
};

/*
1 = 8 trianles
2 = 32 trianles
3 = 128 trianles
4 = 512 trianles
5 = 2048 trianles
*/
#define SPHERE_GEN 4

class Shape: public Object
{
private:
	Uint16 flags;
	bool changed = true;
	bool visible = true;
public:
	std::vector<Vector4> vertices;
	std::vector<Vector4> vertices_o;
	std::vector<Vector4> vertices_w;
	std::vector<Vector4> vertices_c;
	std::vector<Vector2i> vertices_i_p;

	std::vector<Vector3i> triangles_indices;

	std::vector<Vector3> normals;
	std::vector<Vector3> tangents;
	std::vector<Vector3> bitangent;
	std::vector<Vector2> texCoords;

	std::string material_name;
	Material* p_material = NULL;

	Matrix4 transform;

	Shape();
	~Shape();

	virtual bool build() = 0;
	void setTransform();
	
	void setFlag(Uint16);
	void resetFlag(Uint16);
	bool isFlagSet(Uint16);
	bool toggleFlag(Uint16);

	// bool isChanged();
	// void setChanged(bool);
	// bool isVisible();
	// void setVisible(bool);

	void Transform(std::vector<Vector4>*, std::vector<Vector4>*, Matrix4*);
	void cuTransfomLuncher(std::vector<Vector4>*, Matrix4*);

	void drawVertices(SDL_Surface*);
	void drawTriangles(SDL_Surface*);
	void drawBasis(SDL_Surface*);
	void drawNormalss(SDL_Surface*);
	void drawBVH(SDL_Surface*);
};
