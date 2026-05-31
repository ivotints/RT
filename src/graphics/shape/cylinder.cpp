#include "cylinder.hpp"
#include "shape_lib.hpp"

Cylinder::Cylinder(size_t& id_) : Shape(id_)
{
	this->type = ObjectType::CYLINDER;
	// this->type = ObjectType::PYRAMID;
}

Cylinder::~Cylinder()
{}

bool Cylinder::build(shape_lib_element& sle) {
	vertices = sle.vertices;
	normals = sle.normals;
	texture = sle.texture;
	mesh = sle.mesh;
	mesh_n = sle.mesh_n;
	mesh_t = sle.mesh_t;

	basis.i = basis.i * radius;
	basis.j = basis.j * height;
	basis.k = basis.k * radius;
	this->transform();
	return true;
}
