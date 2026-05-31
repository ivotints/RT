#include <cfloat>
#include <algorithm>
#include "sphere.hpp"
#include "shape_lib.hpp"

Sphere::Sphere(size_t& id_) : Shape(id_)
{
	this->type = ObjectType::SPHERE;
}

Sphere::~Sphere()
{}

inline glsl::vec4 newVertex(const glsl::vec4& v0, const glsl::vec4& v1, float r) {
	glsl::vec4	result;

	result = (v0 + v1) * .5f;
	result.w = 0.f;
	float f = glsl::length(result);

	f = r / f;
	if (f > EPS_GEOM)
		result = result * f;

	result.w = 1.f;
	return (result);
}

inline int getVertex (const glsl::vec4& v4, std::vector<glsl::vec4>& vrtxs) {
	int result;
	std::vector<glsl::vec4>::iterator it = std::find(vrtxs.begin(), vrtxs.end(), v4);
	if (it != vrtxs.end()) {
		result = std::distance(vrtxs.begin(), it);
		return result;
	}
	vrtxs.push_back(v4); 
	return vrtxs.size() - 1;
}

bool Sphere::build(shape_lib_element& sle) {
	/*std::vector<VectorI3> _indices;
	this->vertices.push_back(glsl::vec4(0.f, this->radius, 0.f, 1.f));	// front
	this->vertices.push_back(glsl::vec4(0.f, 0.f, this->radius, 1.f));	// up
	this->vertices.push_back(glsl::vec4(this->radius, 0.f, 0.f, 1.f));	// right
	_indices.push_back(VectorI3(0, 1, 2));
	this->vertices.push_back(glsl::vec4(0.f, 0.f, -this->radius, 1.f));	// down
	_indices.push_back(VectorI3(0, 2, 3));
	this->vertices.push_back(glsl::vec4(-this->radius, 0.f, 0.f, 1.f));	// left
	_indices.push_back(VectorI3(0, 3, 4));
	_indices.push_back(VectorI3(0, 4, 1));
	this->vertices.push_back(glsl::vec4(0.f, -this->radius, 0.f, 1.f));	// back
	_indices.push_back(VectorI3(5, 1, 2));
	_indices.push_back(VectorI3(5, 2, 3));
	_indices.push_back(VectorI3(5, 3, 4));
	_indices.push_back(VectorI3(5, 4, 1));

	std::vector<VectorI3> tmp_indices;
	int tri_size, vrtx[3];
	glsl::vec4 v4;
	for (int gen = 1; gen < SPHERE_GEN; ++gen) {
		tri_size = _indices.size();
		for (int t = 0; t < tri_size; ++t) {
			v4 = newVertex(this->vertices[_indices[t].x], this->vertices[_indices[t].y], this->radius);
			vrtx[0] = getVertex(v4, this->vertices);
			v4 = newVertex(this->vertices[_indices[t].y], this->vertices[_indices[t].z], this->radius);
			vrtx[1] = getVertex(v4, this->vertices);
			v4 = newVertex(this->vertices[_indices[t].z], this->vertices[_indices[t].x], this->radius);
			vrtx[2] = getVertex(v4, this->vertices);
			tmp_indices.push_back(VectorI3(_indices[t].x, vrtx[0], vrtx[2]));
			tmp_indices.push_back(VectorI3(vrtx[0], _indices[t].y, vrtx[1]));
			tmp_indices.push_back(VectorI3(vrtx[2], vrtx[1], _indices[t].z));
			tmp_indices.push_back(VectorI3(vrtx[0], vrtx[1], vrtx[2]));
		}
		_indices = tmp_indices;
		tmp_indices.clear();
	}

	this->mesh = _indices;

	std::vector<glsl::vec4>::iterator it = vertices.begin();
	for (; it != vertices.end(); ++it) {
		glsl::vec3 v3 = glsl::normalize(glsl::vec3(*it));
		normals.push_back(glsl::vec4(v3, 0.f));
	}*/
	
	vertices = sle.vertices;
	normals = sle.normals;
	texture = sle.texture;
	mesh = sle.mesh;
	mesh_n = sle.mesh_n;
	mesh_t = sle.mesh_t;

	basis.i = basis.i * radius;
	basis.j = basis.j * radius;
	basis.k = basis.k * radius;
	this->transform();
	return true;
}
