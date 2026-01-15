#include <algorithm>
#include "bvh.hpp"
#include "camera.hpp"
#include "shape.hpp"
#include "utils.hpp"

BVHNode* buildBVH(std::vector<Shape*>& shapes, size_t start, size_t end) {
	if (start >= end) return nullptr;

	BVHNode* p_node = new BVHNode();

	// вычисляем AABB для всех объектов в диапазоне
	p_node->aabb = shapes[start]->blas->aabb;
	for (size_t i = start + 1; i < end; ++i)
		p_node->aabb.expand(shapes[i]->blas->aabb);

	size_t count = end - start;

	// Leaf
	if (count == 1) {
		p_node->leaf = new ObjectLeaf(shapes[start]);
		return p_node;
	}

	// Выбираем ось для сплита (longest axis)
	glsl::vec4 size = p_node->aabb.max - p_node->aabb.min;
	int axis = 0;
	if (size.y > size.x && size.y > size.z) axis = 1;
	else if (size.z > size.x && size.z > size.y) axis = 2;

	// Сортируем объекты по центру AABB вдоль axis
	std::sort(shapes.begin() + start, shapes.begin() + end,
		[axis](Shape* a, Shape* b) {
			float ca = (a->blas->aabb.min[axis] + a->blas->aabb.max[axis]) * 0.5f;
			float cb = (b->blas->aabb.min[axis] + b->blas->aabb.max[axis]) * 0.5f;
			return ca < cb;
		});

	// Делим пополам
	size_t mid = start + count / 2;
	p_node->left  = buildBVH(shapes, start, mid);
	p_node->right = buildBVH(shapes, mid, end);

	return p_node;
}

void refitTLAS(BVHNode* p_node) {
    if (!p_node) return;

    if (p_node->leaf) {
        // Leaf содержит объект
        Shape* shape = ((ObjectLeaf*)p_node->leaf)->shape;
        p_node->aabb = shape->blas->aabb;
        return;
    }

    // Рекурсивно refit детей
    refitTLAS(p_node->left);
    refitTLAS(p_node->right);

    // Обновляем AABB внутреннего узла
    p_node->aabb.reset();
    if (p_node->left)  p_node->aabb.expand(p_node->left->aabb);
    if (p_node->right) p_node->aabb.expand(p_node->right->aabb);
}

void traverseBLAS(Shape* p_shape, const BVHNode* p_node, const Frustum& frustum, Camera* camera, RT_Renderer* rt_renderer) {
	FrustumResult result = frustum.intersects(p_node->aabb);

	switch (result)
	{
		case FrustumResult::OUTSIDE:
			return;
		case FrustumResult::INSIDE:
		case FrustumResult::PARTIAL:
			if (p_node->leaf) {
				rt_renderer->renderMesh(
					camera,
					p_shape,
					static_cast<MeshLeaf*>(p_node->leaf)->start,
					static_cast<MeshLeaf*>(p_node->leaf)->count
				);
				return;
			}
			break;
		default:
			break;
	}

	// PARTIAL или INSIDE → идём к детям
	traverseBLAS(p_shape, p_node->left, frustum, camera, rt_renderer);
	traverseBLAS(p_shape, p_node->right, frustum, camera, rt_renderer);
}

inline AABB transformAABB(const AABB& box, const glsl::mat4& M)
{
	// 8 вершин исходного AABB
	glsl::vec4 corners[8] = {
		{ box.min.x, box.min.y, box.min.z, 1.f },
		{ box.max.x, box.min.y, box.min.z, 1.f },
		{ box.min.x, box.max.y, box.min.z, 1.f },
		{ box.max.x, box.max.y, box.min.z, 1.f },
		{ box.min.x, box.min.y, box.max.z, 1.f },
		{ box.max.x, box.min.y, box.max.z, 1.f },
		{ box.min.x, box.max.y, box.max.z, 1.f },
		{ box.max.x, box.max.y, box.max.z, 1.f }
	};

	AABB result;
	result.min = glsl::vec4( FLT_MAX);
	result.max = glsl::vec4(-FLT_MAX);

	for (int i = 0; i < 8; ++i) {
		glsl::vec4 v = M * corners[i];
		result.min = result.min.min(v);
		result.max = result.max.max(v);
	}

	return result;
}

void traverseTLAS(const BVHNode* p_node, const Frustum& frustum, Camera* camera, RT_Renderer* rt_renderer) {
	AABB viewAABB = transformAABB(p_node->aabb, camera->view_matrix);
	FrustumResult result = frustum.intersects(p_node->aabb);

	if (result == FrustumResult::OUTSIDE) return;

	if (p_node->leaf) {
		if (result == FrustumResult::INSIDE) {
			rt_renderer->renderMesh(
				camera,
				static_cast<ObjectLeaf*>(p_node->leaf)->shape
			);
		} else { // PARTIAL
			traverseBLAS(
				static_cast<ObjectLeaf*>(p_node->leaf)->shape,
				static_cast<ObjectLeaf*>(p_node->leaf)->shape->blas,
				frustum,
				camera,
				rt_renderer
			);
		}
		return;
	}
	// PARTIAL или INSIDE → идём к детям
	traverseTLAS(p_node->left, frustum, camera, rt_renderer);
	traverseTLAS(p_node->right, frustum, camera, rt_renderer);
}

BVH::BVH() {
	this->tlas = nullptr;
}

BVH::~BVH() {
	this->deleteNode(this->tlas);
}

void BVH::build(std::vector<Shape*>& shapes) {
	if (this->tlas) this->deleteNode(this->tlas);
	this->tlas = buildBVH(shapes, 0, shapes.size());
}

void BVH::refit() {
	if (this->tlas) return;
	
	refitTLAS(this->tlas);
}

void BVH::deleteNode(BVHNode* p_node) {
	if (!p_node) return;

	deleteNode(p_node->left);
	deleteNode(p_node->right);

	delete p_node->leaf; // <-- полиморфно
	delete p_node;
}

void drawBVH_recursion(const BVHNode* p_node, int depth = 0, int maxDepth = 10) {
	if (!p_node) return;
	if (depth > maxDepth) return;

	// // Получаем вершины
	// std::vector<glsl::vec4> verts;
	// getAABBVertices(node->aabb, verts);

	// // Цвет по глубине (от синего к красному)
	// float t = float(depth) / float(maxDepth);
	// Color c = lerp(Color(0,0,1), Color(1,0,0), t);

	// // Рисуем все рёбра
	// for (int i = 0; i < 12; ++i)
	//	 drawLine(verts[edges[i][0]], verts[edges[i][1]], c);

	// Рекурсивно в детей
	drawBVH_recursion(p_node->left, depth + 1, maxDepth);
	drawBVH_recursion(p_node->right, depth + 1, maxDepth);
}

void BVH::drawDebug() const {
	if (!this->tlas) return;
	// if (depth > maxDepth) return;

	// Получаем вершины
	std::vector<glsl::vec4> verts;
	getAABBVertices(this->tlas->aabb, verts);

	// Цвет по глубине (от синего к красному)
	// float t = float(depth) / float(maxDepth);
	// Color c = lerp(Color(0,0,1), Color(1,0,0), t);

	// Рисуем все рёбра
	// for (int i = 0; i < 12; ++i)
	//	 drawLine(verts[edges[i][0]], verts[edges[i][1]], c);

	// Рекурсивно в детей
	// drawBVH(node->left, depth + 1, maxDepth);
	// drawBVH(node->right, depth + 1, maxDepth);
}
