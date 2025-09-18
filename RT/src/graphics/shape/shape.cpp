#include "shape.hpp"

inline void putPixel(SDL_Surface* p_surface, int x, int y, Uint32 color) {
	x += p_surface->w / 2;
	y += p_surface->h / 2;
	if (x < 0 || y < 0 || x >= p_surface->w || y >= p_surface->h) {
		return; // Защита
	}
	((Uint32*)p_surface->pixels)[y * (p_surface->pitch / 4) + x] = color; // pitch в байтах, делим на 4 для RGBA8888
}

inline void drawLine(SDL_Surface* p_surface, int x0, int y0, int x1, int y1, Uint32 color) {
	int dx = std::abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
	int dy = -std::abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
	int err = dx + dy, e2;

	while (true) {
		putPixel(p_surface, x0, y0, color);
		if (x0 == x1 && y0 == y1) break;
		e2 = 2 * err;
		if (e2 >= dy) { err += dy; x0 += sx; }
		if (e2 <= dx) { err += dx; y0 += sy; }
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
	this->setTransform();
	dst_vertices = src_vertices;
	std::vector<Vector4>::iterator it;
	#ifdef CUDACC
		this->cuTransfomLuncher(&dst_vertices, &m_transform);
	#else
		 it = dst_vertices.begin();
		for (; it != dst_vertices.end(); ++it)
			*it = *it * m_transform;
	#endif
	if (&dst_vertices == &this->vertices_pm) {
		this->vertices_i_p.resize(dst_vertices.size());
		// this->vertices_i_p.clear();
		std::size_t idx = 0;
		it = dst_vertices.begin();
		for (; it != dst_vertices.end(); ++it) {
			this->vertices_i_p[idx] = it->GetVector2i();
			// this->vertices_i_p.push_back(it->GetVector2i());
			std::cout << "World oord: " << this->vertices_w[idx];
			std::cout << " View Matrix: " << this->vertices_c[idx];
			std::cout << " Perspective Projection: " << *it;
			std::cout << " to screen coord: " << this->vertices_i_p[idx].x << ", " << this->vertices_i_p[idx].y << std::endl;
			++idx;
		}
	}
}

void Shape::drawVertices(SDL_Surface* p_surface, Uint32 _color) {
	if (this->type == ObjectType::PLANE)
		return;
	std::vector<Vector2i>::iterator it = this->vertices_i_p.begin();
	for (; it != this->vertices_i_p.end(); ++it)
		putPixel(p_surface, (*it).x, (*it).y, _color);
}

void Shape::drawTriangles(SDL_Surface* p_surface, Uint32 _color) {
	if (this->type == ObjectType::PLANE)
		return;
	std::vector<Vector3i>::iterator it = this->triangles_indices.begin();
	for (; it != this->triangles_indices.end(); ++it) {
		drawLine(p_surface, this->vertices_i_p[(*it).x].x, this->vertices_i_p[(*it).x].y, this->vertices_i_p[(*it).y].x, this->vertices_i_p[(*it).y].y, _color);
		drawLine(p_surface, this->vertices_i_p[(*it).y].x, this->vertices_i_p[(*it).y].y, this->vertices_i_p[(*it).z].x, this->vertices_i_p[(*it).z].y, _color);
		drawLine(p_surface, this->vertices_i_p[(*it).z].x, this->vertices_i_p[(*it).z].y, this->vertices_i_p[(*it).x].x, this->vertices_i_p[(*it).x].y, _color);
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
