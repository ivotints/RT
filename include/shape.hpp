#pragma once
#include <vector>
#include <fstream>
#include "GLSL/glsl.hpp"
#include "graphics.hpp"
#include "object.hpp"
#include "mtl.hpp"
#include "vector_i.hpp"
#include "bvh.hpp"

struct shape_lib_element;

class Shape: public Object
{
private:
public:
	std::vector<glsl::vec4> vertices;		// origin vertex data
	std::vector<glsl::vec4> vertices_w;		// vertex data after rotation, translation, scaling
	std::vector<VectorI3> mesh;				// indeces of verteces of a triangle
	std::vector<VectorI3> mesh_t;
	std::vector<VectorI3> mesh_n;
	std::vector<size_t> triIndices;			// Indeces of triangles for BLAS
	BVHNode* blas = nullptr;				// Bottom Level Acceleration Structure (BVH)

	std::vector<glsl::vec4> normals;
	std::vector<glsl::vec4> normals_w;
	std::vector<glsl::vec4> texture;
	
	// std::vector<glsl::vec3> tangents;
	// std::vector<glsl::vec3> bitangent;

	// std::string material_name;
	// Material* material = nullptr;
	// size_t materialIdx;
	// std::vector<size_t> materialIndices;
	// HitObject ho = HIT_SHAPE;
	float emissiveStrength = 0.f;
	float emissiveAngle = 0.f;
	float cosEmissionAngle = 0.f;
	std::vector<glsl::vec4> emissionSamplePoints;
	std::vector<glsl::vec4> emissionSamplePoints_w;

	Shape(size_t&);
	virtual ~Shape();

	virtual bool build(shape_lib_element&) = 0;
	void createBLAS();
	// void deleteNode(BVHNode*);
	// virtual bool refresh_normals() = 0;
	// void setTransform();

	void transform();
	bool intersectTriangle(size_t, const Ray&, Hit&);

	// void drawVertices(SDL_Surface*, Uint32);
	// void drawTriangles(SDL_Surface*, Uint32);
	// void drawBasis(SDL_Surface*);
	// void drawNormalss(SDL_Surface*);
	// void updateAABB();
	// void drawAABB(SDL_Surface*);

	inline float diagonalLength2(const glsl::vec4& a, const glsl::vec4& b)
	{
		glsl::vec3 d = glsl::vec3(a) - glsl::vec3(b);
		return dot(d, d);
	}
};
