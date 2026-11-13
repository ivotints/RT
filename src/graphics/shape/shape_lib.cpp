#include "shape_lib.hpp"

namespace {

std::string objectTypeFolder(ObjectType ot)
{
	switch (ot)
	{
	case SPHERE:
		return "sphere";
	case CYLINDER:
		return "cylinder";
	case CONE:
		return "cone";
	case CUBE:
		return "cube";
	case PYRAMID:
		return "pyramid";
	case ICOSPHERE:
		return "icosphere";
	case CONE_TRUNC:
		return "cone_trunc";
	case PYRAMID_TRUNC:
		return "pyramid_trunc";
	case TORUS:
		return "torus";
	case SPHERE_ALT:
		return "sphere_alt";
	case SQUARE_LIGHT:
		return "square_light";
	case CIRCLE_LIGHT:
		return "circle_light";
	default:
		return std::to_string(static_cast<int>(ot));
	}
}

std::string objectTypeFolderLegacy(ObjectType ot)
{
	return std::to_string(static_cast<int>(ot));
}

bool hasShapeData(const std::string& path)
{
	std::ifstream in(path + "/shape.v", std::ios::binary);
	return in.good();
}

} // namespace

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
	load(SPHERE_ALT);
	// load(SQUARE_LIGHT);
	// load(CIRCLE_LIGHT);
}

Shape_Lib::~Shape_Lib()  
{}

bool Shape_Lib::save(Shape& shape) {
	std::string path = SHAPE_LIB_PATH;
	path.append(objectTypeFolder(shape.type));

	saveVector(shape.vertices, path + "/shape.v");
	saveVector(shape.normals, path + "/shape.vn");
	saveVector(shape.texture, path + "/shape.vt");
	saveVector(shape.mesh, path + "/shape.f");
	saveVector(shape.mesh_n, path + "/shape.n");
	saveVector(shape.mesh_t, path + "/shape.t");

	return true;
}

bool Shape_Lib::load(ObjectType ot) {
	std::string path = SHAPE_LIB_PATH;
	path.append(objectTypeFolder(ot));

	if (!hasShapeData(path))
	{
		path = SHAPE_LIB_PATH;
		path.append(objectTypeFolderLegacy(ot));
	}

	loadVector(lib[ot].vertices, path + "/shape.v");
	loadVector(lib[ot].normals, path + "/shape.vn");
	loadVector(lib[ot].texture, path + "/shape.vt");
	loadVector(lib[ot].mesh, path + "/shape.f");
	loadVector(lib[ot].mesh_n, path + "/shape.n");
	loadVector(lib[ot].mesh_t, path + "/shape.t");

	return true;
}
