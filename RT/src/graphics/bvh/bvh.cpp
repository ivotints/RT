#include <algorithm>
#include "bvh.hpp"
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

BVH::BVH() {
	this->root = nullptr;
}

BVH::~BVH() {
	this->deleteNode(this->root);
}

void BVH::build(std::vector<Shape*>& shapes) {
	if (this->root) this->deleteNode(this->root);
	this->root = buildBVH(shapes, 0, shapes.size());
}

void BVH::refit() {
	if (this->root) return;
	
	refitTLAS(this->root);
}

// void BVH::transform(glsl::mat4& view_matrix, glsl::mat4& perspective_matrix) {
// 	if (!this->root) return;
	
// 	(void)view_matrix;
// 	(void)perspective_matrix;
// }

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
	if (!this->root) return;
	// if (depth > maxDepth) return;

	// Получаем вершины
	std::vector<glsl::vec4> verts;
	getAABBVertices(this->root->aabb, verts);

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
