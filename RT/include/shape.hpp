#pragma once
#include <vector>
#include "GLSL/glsl.hpp"
#include "graphics.hpp"
#include "object.hpp"
#include "vector_i.hpp"
#include "bvh.hpp"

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
	std::vector<glsl::vec4> vertices;		// origin vertex data
	std::vector<glsl::vec4> vertices_w;		// vertex data after rotation, translation, scaling
	std::vector<glsl::vec4> vertices_c;		// eye vertex data
	std::vector<glsl::vec4> vertices_pm;	// clip coordinates
	std::vector<glsl::vec3> NDC;			// Normalized Device Coordinates (NDC)
	std::vector<VectorI4> vertices_i;		// display coordinates
	AABB aabb;								// Box of BVH

	std::vector<VectorI3> triangles_indices;

	std::vector<glsl::vec3> normals;
	std::vector<glsl::vec3> tangents;
	std::vector<glsl::vec3> bitangent;
	std::vector<glsl::vec2> texCoords;

	std::string material_name;
	Material* p_material = NULL;

	glsl::mat4 transform;

	Shape();
	virtual ~Shape();

	virtual bool build() = 0;
	// virtual bool refresh_normals() = 0;
	void setTransform();

	void Transform(glsl::mat4&, std::vector<glsl::vec4>&, std::vector<glsl::vec4>&);
	void cuTransfomLuncher(glsl::mat4*, std::vector<glsl::vec4>*);

	void drawVertices(SDL_Surface*, Uint32);
	void drawTriangles(SDL_Surface*, Uint32);
	void drawBasis(SDL_Surface*);
	void drawNormalss(SDL_Surface*);
	void updateAABB();
	void drawAABB(SDL_Surface*);
};
