#pragma once

#include <cmath>
#include "frame_buffer.hpp"
#include "vector_i.hpp"
#include "GLSL/glsl.hpp"
#include "app_window.hpp"

#define W_EPS 1e-5f

struct PointZ
{
	VectorI2 p;
	float ndc_z;
	float clip_w;
};

inline PointZ getPointZ(const glsl::mat4& view_projection_matrix, const glsl::vec4& point_world) {
	glsl::vec4 point_clip = view_projection_matrix * point_world;
	glsl::vec3 ndc = glsl::vec3(
		point_clip.x / point_clip.w,
		point_clip.y / point_clip.w,
		point_clip.z / point_clip.w
	);
	VectorI2 vi = VectorI2(
		static_cast<int>(round((ndc.x * 0.5f + 0.5f) * AppWindow::width)),
		static_cast<int>(round((1.0f - (ndc.y * 0.5f + 0.5f)) * AppWindow::height))
	);
	return PointZ {vi, ndc.z, point_clip.w};
}

inline float lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

// inline void drawLine(FrameBuffer* frame_buffer, PointZ p1, PointZ p2, Uint32 color) {
// 	int dx =  std::abs(p2.p.x - p1.p.x), sx = p1.p.x < p2.p.x ? 1 : -1;
// 	int dy = -std::abs(p2.p.y - p1.p.y), sy = p1.p.y < p2.p.y ? 1 : -1;
// 	int err = dx + dy, e2;

// 	while (true) {
// 		frame_buffer->putPixel(p1.p.x, p1.p.y, 0.f, color);
// 		if (p1.p.x == p2.p.x && p1.p.y == p2.p.y) break;
// 		e2 = 2 * err;
// 		if (e2 >= dy) { err += dy; p1.p.x += sx; }
// 		if (e2 <= dx) { err += dx; p1.p.y += sy; }
// 	}
// }

inline void drawLine(FrameBuffer* frame_buffer, PointZ p1, PointZ p2, Uint32 color) {
	if (p1.clip_w <= W_EPS || p2.clip_w <= W_EPS) return;
    int dx =  std::abs(p2.p.x - p1.p.x), sx = p1.p.x < p2.p.x ? 1 : -1;
    int dy = -std::abs(p2.p.y - p1.p.y), sy = p1.p.y < p2.p.y ? 1 : -1;
    int err = dx + dy, e2;

    int primary_len = std::max(dx, -dy); // line length in pixels
    int step = 0;

    while (true) {
        float t = (primary_len == 0) ? 0.0f : float(step) / float(primary_len);
        float ndc_z = lerp(p1.ndc_z, p2.ndc_z, t);

        frame_buffer->setPixel(p1.p.x, p1.p.y, ndc_z, color);

        if (p1.p.x == p2.p.x && p1.p.y == p2.p.y) break;

        e2 = 2 * err;
        if (e2 >= dy) { err += dy; p1.p.x += sx; }
        if (e2 <= dx) { err += dx; p1.p.y += sy; }

        step++;
    }
}
