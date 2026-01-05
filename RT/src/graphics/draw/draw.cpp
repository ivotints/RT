#include <vector>
#include "draw.hpp"
#include "vector_i.hpp"

void drawVertices(FrameBuffer* frame_buffer, std::vector<VectorI4>& coords, Uint32 _color) {
	std::vector<VectorI4>::iterator it = coords.begin();
	for (; it != coords.end(); ++it)
		putPixel(frame_buffer, *it, _color);
}

void drawTriangles(FrameBuffer* frame_buffer, std::vector<VectorI4>& coords, std::vector<VectorI3>& triangles, Uint32 _color) {
	std::vector<VectorI3>::iterator it = triangles.begin();
	for (; it != triangles.end(); ++it) {
		drawLine(frame_buffer, coords[(*it).x], coords[(*it).y], _color);
		drawLine(frame_buffer, coords[(*it).y], coords[(*it).z], _color);
		drawLine(frame_buffer, coords[(*it).z], coords[(*it).x], _color);
	}
}
