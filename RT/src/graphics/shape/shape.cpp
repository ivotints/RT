#include <cfloat>
#include "shape.hpp"
#include "app_window.hpp"

inline void putPixel(SDL_Surface* p_surface, Vector4i p, Uint32 color) {
	if (p.x < 0 || p.y < 0 || p.x >= p_surface->w || p.y >= p_surface->h)// || p.z <= 0)
		return; // Защита
	((Uint32*)p_surface->pixels)[p.y * (p_surface->pitch / 4) + p.x] = color; // pitch в байтах, делим на 4 для RGBA8888
}

inline void drawLine(SDL_Surface* p_surface, Vector4i p1, Vector4i p2, Uint32 color) {
	if (p1.x < 0 || p1.y < 0 || p1.x >= p_surface->w || p1.y >= p_surface->h)// || p1.z <= 0)
		return; // Защита

	if (p2.x < 0 || p2.y < 0 || p2.x >= p_surface->w || p2.y >= p_surface->h)// || p2.z <= 0)
		return; // Защита

	int dx =  std::abs(p2.x - p1.x), sx = p1.x < p2.x ? 1 : -1;
	int dy = -std::abs(p2.y - p1.y), sy = p1.y < p2.y ? 1 : -1;
	int err = dx + dy, e2;

	while (true) {
		putPixel(p_surface, p1, color);
		if (p1.x == p2.x && p1.y == p2.y) break;
		e2 = 2 * err;
		if (e2 >= dy) { err += dy; p1.x += sx; }
		if (e2 <= dx) { err += dx; p1.y += sy; }
	}
}

Shape::Shape()
{
	this->setFlag(DIRTY_AABB);
}

Shape::~Shape()
{}

void Shape::setTransform()
{
	glsl::mat4& M = this->transform;
    M[0] = glsl::vec4(basis.i, 0.f);       // right
    M[1] = glsl::vec4(basis.j, 0.f);       // up
    M[2] = glsl::vec4(basis.k, 0.f);       // forward
    M[3] = glsl::vec4(basis.coord, 1.f);   // position

	std::cout << "set Transform Matrix (" << this << "):" << std::endl << M;
}

inline glsl::vec3 GetNDC (glsl::vec4& v) {
	return glsl::vec3(
		v.x / v.w,
		v.y / v.w,
		v.z
	);
};

inline Vector4i getScreenCoords(glsl::vec3& ndc) {
	return Vector4i(
		static_cast<int>(round((ndc.x + 1) * 0.5f * AppWindow::width)),
		static_cast<int>(round((1 - ndc.y) * 0.5f * AppWindow::height)),
		static_cast<int>(round(ndc.z > 0 ? 1 : -1)),
		0
	);
};

void Shape::Transform(glsl::mat4& m_transform, std::vector<glsl::vec4>& src_vertices, std::vector<glsl::vec4>& dst_vertices) {
	if (this->type == ObjectType::PLANE ||
		src_vertices.size() == 0)
		return;
	dst_vertices = src_vertices;
	// #ifdef CUDACC
	// 	this->cuTransfomLuncher(&m_transform, &dst_vertices);
	// #else
		std::vector<glsl::vec4>::iterator it1 = dst_vertices.begin();
		for (; it1 != dst_vertices.end(); ++it1)
			*it1 = m_transform * *it1;
	// #endif
	if (&dst_vertices == &this->vertices_pm) {
		this->NDC.resize(dst_vertices.size());
		this->vertices_i.resize(dst_vertices.size());
		std::size_t idx = 0;
		std::vector<glsl::vec4>::iterator it2= dst_vertices.begin();
		for (; it2 != dst_vertices.end(); ++it2) {
			this->NDC[idx] = GetNDC(*it2);
			this->vertices_i[idx] = getScreenCoords(this->NDC[idx]);
			std::cout << "World coord: " << this->vertices_w[idx];
			std::cout << " View Matrix: " << this->vertices_c[idx];
			std::cout << " Perspective Projection: " << *it2;
			std::cout << " NDC: " << this->NDC[idx];
			std::cout << " Screen coord: " << RED << this->vertices_i[idx].x << RESET << ", " << GRN << this->vertices_i[idx].y << RESET << std::endl;
			++idx;
		}
	}
}

void Shape::drawVertices(SDL_Surface* p_surface, Uint32 _color) {
	if (this->type == ObjectType::PLANE)
		return;
	std::vector<Vector4i>::iterator it = this->vertices_i.begin();
	for (; it != this->vertices_i.end(); ++it)
		putPixel(p_surface, *it, _color);
}

void Shape::drawTriangles(SDL_Surface* p_surface, Uint32 _color) {
	if (this->type == ObjectType::PLANE)
		return;
	std::vector<Vector3i>::iterator it = this->triangles_indices.begin();
	for (; it != this->triangles_indices.end(); ++it) {
		drawLine(p_surface, this->vertices_i[(*it).x], this->vertices_i[(*it).y], _color);
		drawLine(p_surface, this->vertices_i[(*it).y], this->vertices_i[(*it).z], _color);
		drawLine(p_surface, this->vertices_i[(*it).z], this->vertices_i[(*it).x], _color);
	}
}

void Shape::drawBasis(SDL_Surface* p_surface) {
	if (this->type == ObjectType::PLANE)
		return;
	(void)p_surface;
}

void Shape::drawNormalss(SDL_Surface* p_surface) {
	if (this->type == ObjectType::PLANE)
		return;
	(void)p_surface;
}

void Shape::drawAABB(SDL_Surface* p_surface) {
	if (this->type == ObjectType::PLANE)
		return;
	(void)p_surface;
}
