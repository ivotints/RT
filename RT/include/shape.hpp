#pragma once
#include <vector>
#include "graphics.hpp"
#include "object.hpp"
#include "vector4.hpp"
#include "vector3.hpp"
#include "vector2.hpp"
#include "matrix4.hpp"
#include "cuda_simd.hpp"
#include "vector_i.hpp"

/*
1 = 8 trianles
2 = 32 trianles
3 = 128 trianles
4 = 512 trianles
5 = 2048 trianles
*/

class Shape: public Object
{
private:
public:
	std::vector<Vector4> vertices;		// origin vertex data
	std::vector<Vector4> vertices_w;	// vertex data after rotation, translation, scaling
	std::vector<Vector4> vertices_c;	// eye vertex data
	std::vector<Vector4> vertices_pm;	// clip coordinates
	std::vector<Vector4i> vertices_i;	// Normalized Device Coordinates (NDC)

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
	// virtual bool refresh_normals() = 0;
	void setTransform();

	void Transform(std::vector<Vector4>&, std::vector<Vector4>&, Matrix4&);
	void cuTransfomLuncher(std::vector<Vector4>*, Matrix4*);

	void drawVertices(SDL_Surface*, Uint32);
	void drawTriangles(SDL_Surface*, Uint32);
	void drawBasis(SDL_Surface*);
	void drawNormalss(SDL_Surface*);
	void drawBVH(SDL_Surface*);
};
