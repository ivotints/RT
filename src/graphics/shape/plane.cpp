#include "plane.hpp"

Plane::Plane(size_t& id_) : Object(id_)
{
	this->type = ObjectType::PLANE;
	ho = HIT_PLANE;
}

Plane::~Plane()
{
	// delete material;
}

// bool Plane::build(shape_lib_element& sle) {
// 	(void)sle;

// 	vertices.clear();
// 	normals.clear();
// 	mesh.clear();
// 	mesh_n.clear();
// 	mesh_t.clear();

// 	const float hx = halfSize.x;
// 	const float hz = halfSize.y;

// 	vertices.emplace_back(-hx, 0.f, -hz, 1.f);
// 	vertices.emplace_back( hx, 0.f, -hz, 1.f);
// 	vertices.emplace_back( hx, 0.f,  hz, 1.f);
// 	vertices.emplace_back(-hx, 0.f,  hz, 1.f);

// 	normals.emplace_back(0.f, 1.f, 0.f, 0.f);

// 	mesh.emplace_back(0, 1, 2);
// 	mesh.emplace_back(0, 2, 3);

// 	mesh_n.emplace_back(0, 0, 0);
// 	mesh_n.emplace_back(0, 0, 0);

// 	transform();
// 	return true;
// }
