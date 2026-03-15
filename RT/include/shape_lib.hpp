#pragma once
#include <vector>
#include <map>
#include <fstream>
#include "GLSL/glsl.hpp"
#include "vector_i.hpp"
#include "shape.hpp"

#define SHAPE_LIB_PATH "./shape_lib/"
#define SHAPE_LIB_VERTICES_FILE_NAME "/vertices.bin"
#define SHAPE_LIB_NORMALS_FILE_NAME "/normals.bin"
#define SHAPE_LIB_MESH_FILE_NAME "/mesh.bin"

struct shape_lib_element
{
	std::vector<glsl::vec4> vertices;
	std::vector<VectorI3> mesh;
	std::vector<glsl::vec4> normals;
};

class Shape_Lib
{
public:
	Shape_Lib();
	virtual ~Shape_Lib();

	std::map<ObjectType, shape_lib_element> lib;

	bool save(Shape&);
	bool load(ObjectType);

	bool save(const std::string&);
	bool load(const std::string&);

	template<typename T>
	inline void saveVector(const std::vector<T>& v, const std::string& filename)
	{
		std::ofstream out(filename.c_str(), std::ios::binary);

		size_t size = v.size();
		out.write(reinterpret_cast<const char*>(&size), sizeof(size));
		out.write(reinterpret_cast<const char*>(&v[0]), size * sizeof(T));
	};

	template<typename T>
	inline void loadVector(std::vector<T>& v, const std::string& filename)
	{
		std::ifstream in(filename.c_str(), std::ios::binary);

		size_t size;
		in.read(reinterpret_cast<char*>(&size), sizeof(size));

		v.clear();
		v.resize(size);
		in.read(reinterpret_cast<char*>(&v[0]), size * sizeof(T));
	};
};
