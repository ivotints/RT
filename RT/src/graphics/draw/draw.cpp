#include <vector>
#include "draw.hpp"
#include "vector_i.hpp"
#include "bvh.hpp"
#include "app_window.hpp"
#include "color.hpp"

// void drawVertices(FrameBuffer* frame_buffer, std::vector<VectorI4>& coords, Uint32 _color) {
// 	std::vector<VectorI4>::iterator it = coords.begin();
// 	for (; it != coords.end(); ++it)
// 		putPixel(frame_buffer, *it, _color);
// }

// void drawTriangles(FrameBuffer* frame_buffer, std::vector<VectorI4>& coords, std::vector<VectorI3>& triangles, Uint32 _color) {
// 	std::vector<VectorI3>::iterator it = triangles.begin();
// 	for (; it != triangles.end(); ++it) {
// 		drawLine(frame_buffer, coords[(*it).x], coords[(*it).y], _color);
// 		drawLine(frame_buffer, coords[(*it).y], coords[(*it).z], _color);
// 		drawLine(frame_buffer, coords[(*it).z], coords[(*it).x], _color);
// 	}
// }

void drawBVH (AppWindow* appWin, const BVHNode* node, int depth, int maxDepth) {
	// if (!this->tlas) return;
	if (!node) return;
	if (depth > maxDepth) return;

	// Получаем вершины
	std::vector<glsl::vec4> verts;
	getAABBVertices(node->aabb, verts);

	// Цвет по глубине (от синего к красному)
	Color color;
	color.setPixelFormat(BVH_START_COLOR);
	color.add(0, 20 * depth, -20 * depth);
	PointZ pz1, pz2;
	Camera* camera = appWin->getActiveCamera();

	// Рисуем все рёбра
	for (int i = 0; i < 12; ++i) {
		pz1 = getPointZ(camera->view_projection_matrix, verts[edges[i][0]]);
		pz2 = getPointZ(camera->view_projection_matrix, verts[edges[i][1]]);
		drawLine(appWin->p_rt_renderer->getFrameBuffer(), pz1, pz2, color.getPixelFormat());
	}

	// Рекурсивно в детей
	drawBVH(appWin, node->left, depth + 1, maxDepth);
	drawBVH(appWin, node->right, depth + 1, maxDepth);
}
