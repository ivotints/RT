#include <vector>
#include "draw.hpp"
#include "vector_i.hpp"

void drawVertices(SDL_Surface* p_surface, std::vector<VectorI4>& coords, Uint32 _color) {
	std::vector<VectorI4>::iterator it = coords.begin();
	for (; it != coords.end(); ++it)
		putPixel(p_surface, *it, _color);
}

void drawTriangles(SDL_Surface* p_surface, std::vector<VectorI4>& coords, std::vector<VectorI3>& triangles, Uint32 _color) {
	std::vector<VectorI3>::iterator it = triangles.begin();
	for (; it != triangles.end(); ++it) {
		drawLine(p_surface, coords[(*it).x], coords[(*it).y], _color);
		drawLine(p_surface, coords[(*it).y], coords[(*it).z], _color);
		drawLine(p_surface, coords[(*it).z], coords[(*it).x], _color);
	}
}
