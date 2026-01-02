#include <algorithm>
#include "bvh.hpp"
#include "shape.hpp"
#include "utils.hpp"

BVHNode* buildMeshBVH(
    const std::vector<glsl::vec4>& vertices,
    const std::vector<VectorI3>& triangles,
    size_t firstTri,
    size_t triCount,
    size_t maxLeafTris = 4)
{
    size_t end = firstTri + triCount;
	if (triCount == 0) return nullptr;

    BVHNode* p_node = new BVHNode();

    // AABB
    p_node->aabb = AABB(glsl::vec4(vertices[triangles[firstTri].x]),
                      glsl::vec4(vertices[triangles[firstTri].x]));
    for (size_t i = firstTri; i < end; ++i) {
        const VectorI3& tri = triangles[i];
        p_node->aabb.expand(glsl::vec4(vertices[tri.x]));
        p_node->aabb.expand(glsl::vec4(vertices[tri.y]));
        p_node->aabb.expand(glsl::vec4(vertices[tri.z]));
    }

    size_t count = end - firstTri;

    // Leaf
    if (count <= maxLeafTris) {
		p_node->leaf = new MeshLeaf(firstTri, triCount);
        return p_node;
    }

    // Выбираем ось для сплита
    glsl::vec4 size = p_node->aabb.max - p_node->aabb.min;
    int axis = 0;
    if (size.y > size.x && size.y > size.z) axis = 1;
    else if (size.z > size.x && size.z > size.y) axis = 2;

    // Сортировка треугольников по центру вдоль axis
	std::vector<VectorI3> trianglesCopy = triangles;
    std::sort(trianglesCopy.begin() + firstTri, trianglesCopy.begin() + triCount,
    [&vertices, axis](const VectorI3& a, const VectorI3& b) {
        float ca = (vertices[a.x][axis] + vertices[a.y][axis] + vertices[a.z][axis]) / 3.0f;
        float cb = (vertices[b.x][axis] + vertices[b.y][axis] + vertices[b.z][axis]) / 3.0f;
        return ca < cb;
    });

    // size_t mid = firstTri + (count * .5f);
    // p_node->left  = buildMeshBVH(vertices, triangles, firstTri, mid, maxLeafTris);
    // p_node->right = buildMeshBVH(vertices, triangles, mid, end, maxLeafTris);

    return p_node;
}

// wrapper
BVHNode* buildMeshBVH(const std::vector<glsl::vec4>& vertices,
                          const std::vector<VectorI3>& triangles,
                          size_t maxLeafTris = 4)
{
    return buildMeshBVH(vertices, triangles, 0, triangles.size(), maxLeafTris);
}

BVHNode* buildBVH(std::vector<Shape*>& shapes, size_t start, size_t end) {
	if (start >= end) return nullptr;

    BVHNode* p_node = new BVHNode();

    // вычисляем AABB для всех объектов в диапазоне
    p_node->aabb = shapes[start]->aabb;
    for (size_t i = start + 1; i < end; ++i)
        p_node->aabb.expand(shapes[i]->aabb);

    size_t count = end - start;

    // Leaf
    if (count == 1) {
        p_node->leaf = new ObjectLeaf(shapes[start]);
		if (shapes[start]->vertices_w.size() > 0 && shapes[start]->mesh.size() > 64)
        	p_node->right = buildMeshBVH(shapes[start]->vertices_w, shapes[start]->mesh);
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
            float ca = (a->aabb.min[axis] + a->aabb.max[axis]) * 0.5f;
            float cb = (b->aabb.min[axis] + b->aabb.max[axis]) * 0.5f;
            return ca < cb;
        });

    // Делим пополам
    size_t mid = start + count / 2;
    p_node->left  = buildBVH(shapes, start, mid);
    p_node->right = buildBVH(shapes, mid, end);

    return p_node;
}

// void meshTransform(MeshBVHNode* p_node, glsl::mat4& view_matrix, glsl::mat4& perspective_matrix) {
// 	if (!p_node) return;

// 	transform(view_matrix, p_node->aabb.verteces_w, p_node->aabb.verteces_c);
// 	transform(view_matrix, p_node->aabb.verteces_c, p_node->aabb.verteces_pm);
// 	getScreenCoords(p_node->aabb.verteces_pm, p_node->aabb.verteces_i);

// 	if (p_node->left)
// 		meshTransform(p_node->left, view_matrix, perspective_matrix);
	
// 	if (p_node->right)
// 		meshTransform(p_node->right, view_matrix, perspective_matrix);
// }

// void transform_(BVHNode* p_node, glsl::mat4& view_matrix, glsl::mat4& perspective_matrix) {
// 	if (!p_node) return;

// 	transform(view_matrix, p_node->aabb.verteces_w, p_node->aabb.verteces_c);
// 	transform(view_matrix, p_node->aabb.verteces_c, p_node->aabb.verteces_pm);
// 	getScreenCoords(p_node->aabb.verteces_pm, p_node->aabb.verteces_i);

// 	if (p_node->left)
// 		transform_(p_node->left, view_matrix, perspective_matrix);
	
// 	if (p_node->right)
// 		transform_(p_node->right, view_matrix, perspective_matrix);

// 	if (p_node->meshBVH)
// 		meshTransform(p_node->meshBVH, view_matrix, perspective_matrix);
// }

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

void BVH::transform(glsl::mat4& view_matrix, glsl::mat4& perspective_matrix) {
	if (!this->root) return;
	
	(void)view_matrix;
	(void)perspective_matrix;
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
    //     drawLine(verts[edges[i][0]], verts[edges[i][1]], c);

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
    //     drawLine(verts[edges[i][0]], verts[edges[i][1]], c);

    // Рекурсивно в детей
    // drawBVH(node->left, depth + 1, maxDepth);
    // drawBVH(node->right, depth + 1, maxDepth);
}
