#include "shape_lib.hpp"

Shape_Lib::Shape_Lib()
{
	load(SPHERE);
}

Shape_Lib::~Shape_Lib()  
{}

bool Shape_Lib::save(Shape& shape) {
	std::string path = SHAPE_LIB_PATH;
	path.append(std::to_string(shape.type));

	saveVector(shape.vertices, path + SHAPE_LIB_VERTICES_FILE_NAME);
	saveVector(shape.normals, path + SHAPE_LIB_NORMALS_FILE_NAME);
	saveVector(shape.mesh, path + SHAPE_LIB_MESH_FILE_NAME);

	return true;
}

bool Shape_Lib::load(ObjectType ot) {
	std::string path = SHAPE_LIB_PATH;
	path.append(std::to_string(ot));

	loadVector(lib[ot].vertices, path + SHAPE_LIB_VERTICES_FILE_NAME);
	loadVector(lib[ot].normals, path + SHAPE_LIB_NORMALS_FILE_NAME);
	loadVector(lib[ot].mesh, path + SHAPE_LIB_MESH_FILE_NAME);

	return true;
}

bool Shape_Lib::save(const std::string&) {
	return true;
}

bool Shape_Lib::load(const std::string&) {
	return true;
}
