#include <cfloat>
#include "shape.hpp"

inline void putPixel(SDL_Surface* p_surface, Vector4i p, Uint32 color) {
	// if (p.z < FLT_EPSILON)
	// 	return;

	int x = p.x + p_surface->w * 0.5;
	int y = p.y + p_surface->h * 0.5;
	if (x < 0 || y < 0 || x >= p_surface->w || y >= p_surface->h)
		return; // Защита
	((Uint32*)p_surface->pixels)[y * (p_surface->pitch / 4) + x] = color; // pitch в байтах, делим на 4 для RGBA8888
}

inline void drawLine(SDL_Surface* p_surface, Vector4i p1, Vector4i p2, Uint32 color) {
	// if (p1.z < FLT_EPSILON || p2.z < FLT_EPSILON)
	// 	return;

	int x1 = p1.x + p_surface->w * 0.5;
	int y1 = p1.y + p_surface->h * 0.5;

	if (x1 < 0 || y1 < 0 || x1 >= p_surface->w || y1 >= p_surface->h)
		return; // Защита

	int x2 = p2.x + p_surface->w * 0.5;
	int y2 = p2.y + p_surface->h * 0.5;

	if (x2 < 0 || y2 < 0 || x2 >= p_surface->w || y2 >= p_surface->h)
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
{}

Shape::~Shape()
{}

void Shape::setTransform()
{
	// Row 0 = i
	this->transform.m4[0] = this->basis.i.x;  this->transform.m4[1] = this->basis.i.y;  this->transform.m4[2] = this->basis.i.z;  this->transform.m4[3] = 0.f;
	// Row 1 = j
	this->transform.m4[4] = this->basis.j.x;  this->transform.m4[5] = this->basis.j.y;  this->transform.m4[6] = this->basis.j.z;  this->transform.m4[7] = 0.f;
	// Row 2 = k
	this->transform.m4[8] = this->basis.k.x;  this->transform.m4[9] = this->basis.k.y;  this->transform.m4[10] = this->basis.k.z; this->transform.m4[11] = 0.f;
	// Row 3 = p
	this->transform.m4[12] = this->basis.coord.x; this->transform.m4[13] = this->basis.coord.y; this->transform.m4[14] = this->basis.coord.z; this->transform.m4[15] = 1.f;
}

void Shape::Transform(std::vector<Vector4>& src_vertices, std::vector<Vector4>& dst_vertices, Matrix4& m_transform) {
	if (this->type == ObjectType::PLANE ||
		src_vertices.size() == 0)
		return;
	dst_vertices = src_vertices;
	#ifdef CUDACC
		this->cuTransfomLuncher(&dst_vertices, &m_transform);
	#else
		std::vector<Vector4>::iterator it1 = dst_vertices.begin();
		for (; it1 != dst_vertices.end(); ++it1)
			*it1 = m_transform * *it1;
	#endif
	if (&dst_vertices == &this->vertices_pm) {
		this->vertices_i.resize(dst_vertices.size());
		std::size_t idx = 0;
		std::vector<Vector4>::iterator it2= dst_vertices.begin();
		for (; it2 != dst_vertices.end(); ++it2) {
			this->vertices_i[idx] = it2->GetVector4i();
			std::cout << "World coord: " << this->vertices_w[idx];
			std::cout << " View Matrix: " << this->vertices_c[idx];
			std::cout << " Perspective Projection: " << *it2;
			std::cout << " to screen coord: " << RED << this->vertices_i[idx].x << RESET << ", " << GRN << this->vertices_i[idx].y;
			std::cout << RESET << ", " << BLU << this->vertices_i[idx].z << RESET << ", " << YEL << this->vertices_i[idx].w << RESET << std::endl;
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

void Shape::drawBVH(SDL_Surface* p_surface) {
	if (this->type == ObjectType::PLANE)
		return;
	(void)p_surface;
}
