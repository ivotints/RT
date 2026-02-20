#include <vector>
#include "draw.hpp"
#include "vector_i.hpp"
#include "bvh.hpp"
#include "app_window.hpp"
#include "color.hpp"
#include "logger.hpp"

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

void drawTLAS (AppWindow* appWin, const BVHNode* node, int depth, int maxDepth) {
	if (!node || depth > maxDepth) return;

	// Получаем вершины
	std::vector<glsl::vec4> verts;
	getAABBVertices(node->aabb, verts);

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
	drawTLAS(appWin, node->left, depth + 1, maxDepth);
	drawTLAS(appWin, node->right, depth + 1, maxDepth);
}

void drawShapeBLAS (AppWindow* appWin, const Shape* shape, const BVHNode* node) {
	if (!shape || !node) return;
	if (node->leaf) {
		MeshLeaf* meshLeaf = (MeshLeaf*)node->leaf;
		if (shape == appWin->getActiveShape() &&
				appWin->getActiveShape()->isFlagSet(DRAW_PART_BLAS) &&
				meshLeaf->idx != appWin->blas_index)
			return;
		// Получаем вершины
		std::vector<glsl::vec4> verts;
		getAABBVertices(node->aabb, verts);

		Color color;
		color.setPixelFormat(BVH_START_COLOR);
		PointZ pz1, pz2;
		Camera* camera = appWin->getActiveCamera();

		// Рисуем все рёбра
		for (int i = 0; i < 12; ++i) {
			pz1 = getPointZ(camera->view_projection_matrix, verts[edges[i][0]]);
			pz2 = getPointZ(camera->view_projection_matrix, verts[edges[i][1]]);
			drawLine(appWin->p_rt_renderer->getFrameBuffer(), pz1, pz2, color.getPixelFormat());
		}
	} else {
		// Рекурсивно в детей
		drawShapeBLAS(appWin, shape, node->left);
		drawShapeBLAS(appWin, shape, node->right);
	}
}

void drawShapeBLAS_Leaf (AppWindow* appWin, Shape* shape, const BVHNode* node) {
	if (!shape || !node) return;
	if (node->leaf) {
		MeshLeaf* meshLeaf = (MeshLeaf*)node->leaf;
		if (shape == appWin->getActiveShape() &&
				appWin->getActiveShape()->isFlagSet(DRAW_PART_BLAS) &&
				meshLeaf->idx != appWin->blas_index)
			return;
		// Получаем вершины
		std::vector<glsl::vec4> verts;
		getAABBVertices(node->aabb, verts);

		Color color;
		color.setPixelFormat(BVH_START_COLOR);
		PointZ pz1, pz2;
		// Camera* camera = appWin->getActiveCamera();

		// Рисуем все рёбра
		// for (int i = 0; i < 12; ++i) {
		// 	pz1 = getPointZ(camera->view_projection_matrix, verts[edges[i][0]]);
		// 	pz2 = getPointZ(camera->view_projection_matrix, verts[edges[i][1]]);
		// 	drawLine(appWin->p_rt_renderer->getFrameBuffer(), pz1, pz2, color.getPixelFormat());
		// }
		appWin->p_rt_renderer->renderMesh(appWin, shape,
			static_cast<MeshLeaf*>(node->leaf)->start,
			static_cast<MeshLeaf*>(node->leaf)->count);
	} else {
		drawShapeBLAS_Leaf(appWin, shape, node->left);
		drawShapeBLAS_Leaf(appWin, shape, node->right);
	}
}
