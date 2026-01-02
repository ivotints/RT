#include "shape.hpp"
#include "app_window.hpp"
#include "logger.hpp"
#include "utils.hpp"

Shape::Shape()
{}

Shape::~Shape()
{}

// void Shape::setTransform()
// {
// 	glsl::mat4& M = this->m_transform;
//     M[0] = glsl::vec4(basis.i, 0.f);       // right
//     M[1] = glsl::vec4(basis.j, 0.f);       // up
//     M[2] = glsl::vec4(basis.k, 0.f);       // forward
//     M[3] = glsl::vec4(basis.coord, 1.f);   // position

// 	Logger::log(DEBUG, "Transform Matrix", this->m_transform);
// }

// inline glsl::vec3 GetNDC (glsl::vec4& v) {
// 	return glsl::vec3(
// 		v.x / v.w,
// 		v.y / v.w,
// 		v.z
// 	);
// };

// inline VectorI4 getScreenCoords(glsl::vec3& ndc) {
// 	return VectorI4(
// 		static_cast<int>(round((ndc.x + 1) * 0.5f * AppWindow::width)),
// 		static_cast<int>(round((1 - ndc.y) * 0.5f * AppWindow::height)),
// 		static_cast<int>(round(ndc.z > 0 ? 1 : -1)),
// 		0
// 	);
// };

void Shape::transform() {
	if (this->type == ObjectType::PLANE ||
		this->vertices.empty())
		return;

	glsl::mat4 m4;
    m4[0] = glsl::vec4(basis.i, 0.f);       // right
    m4[1] = glsl::vec4(basis.j, 0.f);       // up
    m4[2] = glsl::vec4(basis.k, 0.f);       // forward
    m4[3] = glsl::vec4(basis.coord, 1.f);   // position

	vec_vec4_transform(m4, this->vertices, this->vertices_w);
	this->updateAABB();
}

// void Shape::drawVertices(SDL_Surface* p_surface, Uint32 _color) {
// 	if (this->type == ObjectType::PLANE)
// 		return;
// 	std::vector<VectorI4>::iterator it = this->vertices_i.begin();
// 	for (; it != this->vertices_i.end(); ++it)
// 		putPixel(p_surface, *it, _color);
// }

// void Shape::drawTriangles(SDL_Surface* p_surface, Uint32 _color) {
// 	if (this->type == ObjectType::PLANE)
// 		return;
// 	std::vector<VectorI3>::iterator it = this->mesh.begin();
// 	for (; it != this->mesh.end(); ++it) {
// 		drawLine(p_surface, this->vertices_i[(*it).x], this->vertices_i[(*it).y], _color);
// 		drawLine(p_surface, this->vertices_i[(*it).y], this->vertices_i[(*it).z], _color);
// 		drawLine(p_surface, this->vertices_i[(*it).z], this->vertices_i[(*it).x], _color);
// 	}
// }

// void Shape::drawBasis(SDL_Surface* p_surface) {
// 	if (this->type == ObjectType::PLANE)
// 		return;
// 	(void)p_surface;
// }

// void Shape::drawNormalss(SDL_Surface* p_surface) {
// 	if (this->type == ObjectType::PLANE)
// 		return;
// 	(void)p_surface;
// }

void Shape::updateAABB() {
	if (vertices_w.empty())
		return;

	std::vector<glsl::vec4>::iterator it = this->vertices_w.begin();
	glsl::vec4 min = *it;
	min.w = 0.f;
	glsl::vec4 max = min;

	for (; it != this->vertices_w.end(); ++it) {
		if (it->x < min.x) min.x = it->x;
		if (it->y < min.y) min.y = it->y;
		if (it->z < min.z) min.z = it->z;

		if (it->x > max.x) max.x = it->x;
		if (it->y > max.y) max.y = it->y;
		if (it->z > max.z) max.z = it->z;
	}

	this->aabb.min = min;
	this->aabb.max = max;
	getAABBVertices(this->aabb, this->aabb.verteces_w);
}

// void Shape::drawAABB(SDL_Surface* p_surface) {
// 	if (this->type == ObjectType::PLANE)
// 		return;
// 	(void)p_surface;
// }
