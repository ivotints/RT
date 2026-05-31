#pragma once
#include <vector>
#include <map>
#include <fstream>
#include "GLSL/glsl.hpp"
#include "vector_i.hpp"
#include "shape.hpp"

#define SHAPE_LIB_PATH "./shape.lib/"

struct shape_lib_element
{
	std::vector<glsl::vec4> vertices;
	std::vector<glsl::vec4> normals;
	std::vector<glsl::vec4> texture;
	std::vector<VectorI3> mesh;
	std::vector<VectorI3> mesh_n;
	std::vector<VectorI3> mesh_t;
};

class Shape_Lib
{
public:
	Shape_Lib();
	virtual ~Shape_Lib();

	std::map<ObjectType, shape_lib_element> lib;

	static bool save(Shape&);
	bool load(ObjectType);

	template<typename T>
	static inline void saveVector(const std::vector<T>& v, const std::string& filename)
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
