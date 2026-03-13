#pragma once
#include <vector>
#include <fstream>
#include "GLSL/glsl.hpp"
#include "graphics.hpp"
#include "object.hpp"
#include "vector_i.hpp"
#include "bvh.hpp"

#define SHAPE_LIB_PATH "./shape_lib/"
#define SHAPE_LIB_VERTICES_FILE_NAME "/vertices.bin"
#define SHAPE_LIB_NORMALS_FILE_NAME "/normals.bin"
#define SHAPE_LIB_MESH_FILE_NAME "/mesh.bin"

class Shape: public Object
{
private:
public:
	std::vector<glsl::vec4> vertices;		// origin vertex data
	std::vector<glsl::vec4> vertices_w;		// vertex data after rotation, translation, scaling
	std::vector<VectorI3> mesh;				// indeces of verteces of a triangle
	std::vector<size_t> triIndices;			// Indeces of triangles for BLAS
	BVHNode* blas = nullptr;				// Bottom Level Acceleration Structure (BVH)

	std::vector<glsl::vec4> normals;
	std::vector<glsl::vec4> normals_w;
	std::vector<glsl::vec3> tangents;
	std::vector<glsl::vec3> bitangent;
	std::vector<glsl::vec2> texCoords;

	std::string material_name;
	Material* material = nullptr;

	Shape(size_t&);
	virtual ~Shape();

	virtual bool build() = 0;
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

	bool save();
	bool load();

	bool save(const std::string&);
	bool load(const std::string&);

	template<typename T>
	inline void saveVector(const std::vector<T>& v, const std::string& filename)
	{
		std::ofstream out(filename.c_str(), std::ios::binary);

		size_t size = v.size();
		out.write(reinterpret_cast<const char*>(&size), sizeof(size));
		out.write(reinterpret_cast<const char*>(&v[0]), size * sizeof(T));
	}

	template<typename T>
	inline void loadVector(std::vector<T>& v, const std::string& filename)
	{
		std::ifstream in(filename.c_str(), std::ios::binary);

		size_t size;
		in.read(reinterpret_cast<char*>(&size), sizeof(size));

		v.clear();
		v.resize(size);
		in.read(reinterpret_cast<char*>(&v[0]), size * sizeof(T));
	}
};
