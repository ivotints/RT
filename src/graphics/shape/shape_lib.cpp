#include "shape_lib.hpp"

Shape_Lib::Shape_Lib()
{
	load(SPHERE);
	load(CYLINDER);
	load(CONE);
	load(CUBE);
	load(PYRAMID);
	load(ICOSPHERE);
	load(CONE_TRUNC);
	load(PYRAMID_TRUNC);
	load(TORUS);
	load(SPHERE_);
}

Shape_Lib::~Shape_Lib()  
{}

bool Shape_Lib::save(Shape& shape) {
	std::string path = SHAPE_LIB_PATH;
	path.append(std::to_string(shape.type));

	saveVector(shape.vertices, path + "/shape.v");
	saveVector(shape.normals, path + "/shape.n");
	saveVector(shape.mesh, path + "/shape.f");
	saveVector(shape.mesh_n, path + "/shape.vn");
	saveVector(shape.mesh_t, path + "/shape.vt");

	return true;
}

bool Shape_Lib::load(ObjectType ot) {
	std::string path = SHAPE_LIB_PATH;
	path.append(std::to_string(ot));

	loadVector(lib[ot].vertices, path + "/shape.v");
	loadVector(lib[ot].normals, path + "/shape.n");
	loadVector(lib[ot].mesh, path + "/shape.f");
	loadVector(lib[ot].mesh_n, path + "/shape.vn");
	loadVector(lib[ot].mesh_t, path + "/shape.vt");

	return true;
}
