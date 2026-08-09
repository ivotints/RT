#include "primitive_shape.hpp"
#include "shape_lib.hpp"

PrimitiveShape::PrimitiveShape(size_t& id_, ObjectType type_) : Shape(id_)
{
	this->type = type_;
}

PrimitiveShape::~PrimitiveShape()
{}

bool PrimitiveShape::build(shape_lib_element& sle)
{
	vertices = sle.vertices;
	normals = sle.normals;
	texture = sle.texture;
	mesh = sle.mesh;
	mesh_n = sle.mesh_n;
	mesh_t = sle.mesh_t;

	basis.i = basis.i * scale.x;
	basis.j = basis.j * scale.y;
	basis.k = basis.k * scale.z;
	this->transform();
	materialIndices.assign(mesh.size(), materialIdx);
	return true;
}
