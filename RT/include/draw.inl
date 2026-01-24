#pragma once

#include <cmath>
#include "frame_buffer.hpp"
#include "vector_i.hpp"

inline void putPixel(FrameBuffer* frame_buffer, VectorI4 p, Uint32 color) {
	if (p.x < 0 || p.y < 0 || p.x >= frame_buffer->width || p.y >= frame_buffer->height)// || p.z <= 0)
		return; // Защита
	// ((Uint32*)frame_buffer->pixels)[p.y * (frame_buffer->pitch / 4) + p.x] = color; // pitch в байтах, делим на 4 для RGBA8888
	frame_buffer->putPixel(p.x, p.y, 0.f, color);
}

inline void drawLine(FrameBuffer* frame_buffer, VectorI4 p1, VectorI4 p2, Uint32 color) {
	// if (p1.x < 0 || p1.y < 0 || p1.x >= frame_buffer->width || p1.y >= frame_buffer->height)// || p1.z <= 0)
	// 	return; // Защита

	// if (p2.x < 0 || p2.y < 0 || p2.x >= frame_buffer->width || p2.y >= frame_buffer->height)// || p2.z <= 0)
	// 	return; // Защита

	int dx =  std::abs(p2.x - p1.x), sx = p1.x < p2.x ? 1 : -1;
	int dy = -std::abs(p2.y - p1.y), sy = p1.y < p2.y ? 1 : -1;
	int err = dx + dy, e2;

	while (true) {
		putPixel(frame_buffer, p1, color);
		if (p1.x == p2.x && p1.y == p2.y) break;
		e2 = 2 * err;
		if (e2 >= dy) { err += dy; p1.x += sx; }
		if (e2 <= dx) { err += dx; p1.y += sy; }
	}
}
