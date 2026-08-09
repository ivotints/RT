#include <algorithm>
#include "bvh.hpp"
#include "camera.hpp"
#include "shape.hpp"
#include "utils.hpp"
#include "app_window.hpp"
#include "draw.hpp"

BVHNode* buildBVH(std::vector<Shape*>& shapes, std::vector<size_t>& shapesIndices, size_t start, size_t end) {
	if (start >= end) return nullptr;

	BVHNode* p_node = new BVHNode();

	// вычисляем AABB для всех объектов в диапазоне
	p_node->aabb = shapes[shapesIndices[start]]->blas->aabb;
	for (size_t i = start + 1; i < end; ++i)
		p_node->aabb.expand(shapes[shapesIndices[i]]->blas->aabb);

	size_t count = end - start;

	// Leaf
	if (count == 1) {
		p_node->leaf = new ShapeLeaf(shapesIndices[start]);
		return p_node;
	}

	// Выбираем ось для сплита (longest axis)
	glsl::vec4 size = p_node->aabb.max - p_node->aabb.min;
	int axis = 0;
	if (size.y > size.x && size.y > size.z) axis = 1;
	else if (size.z > size.x && size.z > size.y) axis = 2;

	// Сортируем объекты по центру AABB вдоль axis
	// std::sort(shapes.begin() + start, shapes.begin() + end,
	// 	[axis](Shape* a, Shape* b) {
	// 		float ca = (a->blas->aabb.min[axis] + a->blas->aabb.max[axis]) * 0.5f;
	// 		float cb = (b->blas->aabb.min[axis] + b->blas->aabb.max[axis]) * 0.5f;
	// 		return ca < cb;
	// 	}
	// );
	std::sort(shapesIndices.begin() + start, shapesIndices.begin() + end,
		[axis, shapes](size_t a_idx, size_t b_idx) {
			Shape* a = shapes[a_idx];
			Shape* b = shapes[b_idx];
			float ca = (a->blas->aabb.min[axis] + a->blas->aabb.max[axis]) * 0.5f;
			float cb = (b->blas->aabb.min[axis] + b->blas->aabb.max[axis]) * 0.5f;
			return ca < cb;
		}
	);

	// Делим пополам
	size_t mid = start + count / 2;
	p_node->left  = buildBVH(shapes, shapesIndices, start, mid);
	p_node->right = buildBVH(shapes, shapesIndices, mid, end);

	return p_node;
}

// void refitTLAS(BVHNode* p_node) {
// 	if (!p_node) return;

// 	if (p_node->leaf) {
// 		// Leaf содержит объект
// 		Shape* shape = ((ShapeLeaf*)p_node->leaf)->shape;
// 		p_node->aabb = shape->blas->aabb;
// 		return;
// 	}

// 	// Рекурсивно refit детей
// 	refitTLAS(p_node->left);
// 	refitTLAS(p_node->right);

// 	// Обновляем AABB внутреннего узла
// 	p_node->aabb.reset();
// 	if (p_node->left)  p_node->aabb.expand(p_node->left->aabb);
// 	if (p_node->right) p_node->aabb.expand(p_node->right->aabb);
// }

void traverseBLAS(Shape* p_shape, const BVHNode* p_node, AppWindow* appWin) {
	if (!p_shape || !p_node || !appWin)
		return;

	FrustumResult result = appWin->getActiveCamera()->frustum.intersects(p_node->aabb);

	switch (result)
	{
		case FrustumResult::OUTSIDE:
			return;
		case FrustumResult::INSIDE:
		// delete after debug - start
			// if (p_node->leaf) {
			// 	if (p_shape->isFlagSet(DRAW_BLAS))
			// 		drawShapeBLAS(appWin, p_shape, p_shape->blas);
			// 	appWin->p_rt_renderer->renderMesh(
			// 		p_shape,
			// 		static_cast<MeshLeaf*>(p_node->leaf)->start,
			// 		static_cast<MeshLeaf*>(p_node->leaf)->count
			// 	);
			// 	return;
			// }
			// break;
		// delete after debug - end
		case FrustumResult::PARTIAL:
			if (p_node->leaf) {
				if (p_shape->isFlagSet(DRAW_BLAS))
					drawShapeBLAS(appWin, p_shape, p_shape->blas);
				appWin->p_rt_renderer->renderMesh(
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
	traverseBLAS(p_shape, p_node->left, appWin);
	traverseBLAS(p_shape, p_node->right, appWin);
}

void traverseTLAS(const BVHNode* p_node, AppWindow* appWin) {
	if (!p_node || !appWin || !appWin->p_world)
		return;

	// // disable BVH for debug (BEGIN)
	// if (p_node->leaf)
	// 	appWin->p_rt_renderer->renderMesh(
	// 				appWin,
	// 				static_cast<ShapeLeaf*>(p_node->leaf)->shape
	// 			);
	// else {
	// 	traverseTLAS(p_node->left, appWin);
	// 	traverseTLAS(p_node->right, appWin);
	// }
	// return;
	// // disable BVH for debug (END)

	FrustumResult result = appWin->getActiveCamera()->frustum.intersects(p_node->aabb);

	if (result == FrustumResult::OUTSIDE) return;

	if (p_node->leaf) {
		size_t index = static_cast<ShapeLeaf*>(p_node->leaf)->shapeIndex;
		Shape* shape = appWin->p_world->shapes[index];
		// Shape* shape = static_cast<ShapeLeaf*>(p_node->leaf)->shape;
		if (result == FrustumResult::INSIDE) {
			if (shape->isFlagSet(DRAW_BLAS))
				drawShapeBLAS(appWin, shape, shape->blas);
			appWin->p_rt_renderer->renderMesh(shape);
		} else { // PARTIAL
			traverseBLAS(shape, shape->blas, appWin );
		}
	} else {
		// PARTIAL или INSIDE → идём к детям
		traverseTLAS(p_node->left, appWin);
		traverseTLAS(p_node->right, appWin);
	}
}

BVH::BVH(World* world_) : world(world_)
{
	this->tlas = nullptr;
}

BVH::~BVH() {
	this->deleteNode(this->tlas);
}

void BVH::build(std::vector<Shape*>& shapes, std::vector<size_t>& shapesIndices) {
	if (this->tlas) this->deleteNode(this->tlas);
	shapesIndices.clear();
	for (size_t n = 0; n < shapes.size(); ++n)
		shapesIndices.push_back(n);
	this->tlas = buildBVH(shapes, shapesIndices, 0, shapes.size());
}

bool BVH::intersectTLAS(const Ray& ray, Hit& hit) {
	if (!tlas)
		return false;

	return intersectTLASNode(*tlas, ray, hit);
}

bool BVH::intersectTLASNode(const BVHNode& node, const Ray& ray, Hit& hit)
{
	// Проверяем пересечение с AABB узла
	// float tmin, tmax;
	// if (!node.aabb.intersect(ray, tmin, tmax))
	if (!node.aabb.intersect(ray))
		return false;

	// Logger::log(INFO, "Intersect TLAS box");
	// Если это лист
	if (node.leaf)
		return intersectBLAS(world->shapes[node.leaf->shapeIndex], ray, hit);

	bool hitLeft = false;
    bool hitRight = false;
	// Рекурсивный обход детей
	if (node.left)
			hitLeft = intersectTLASNode(*node.left, ray, hit);

	if (node.right)
			hitRight = intersectTLASNode(*node.right, ray, hit);

	return hitLeft || hitRight;
}

bool BVH::intersectBLAS(Shape* shape, const Ray& ray, Hit& hit) {
	bool hitAnything = intersectBLASNode(shape, *shape->blas, ray, hit);
	return hitAnything;
}

bool BVH::intersectBLASNode(Shape* shape, const BVHNode& node, const Ray& ray, Hit& hit) const {
	// Проверяем пересечение с AABB узла
	// float tmin, tmax;
	// if (!node.aabb.intersect(ray, tmin, tmax))
	if (!node.aabb.intersect(ray))
		return false;

	bool hitAnything = false;
	// Logger::log(INFO, "Intersect BLAS box");
	// Если это лист
	if (node.leaf)
	{
		// hit.ishited = true;
		MeshLeaf& leaf = *(MeshLeaf*)node.leaf;
		// if (leaf.idx == 16)

		for (size_t i = 0; i < leaf.count; ++i)
		{
			size_t triIdx = leaf.start + i;
			if (shape->intersectTriangle(triIdx, ray, hit))
				hitAnything = true;
		}
		return hitAnything;
	}

	bool hitLeft = false;
    bool hitRight = false;
	// Рекурсивный обход детей
	if (node.left)
			hitLeft = intersectBLASNode(shape, *node.left, ray, hit);

	if (node.right)
			hitRight = intersectBLASNode(shape, *node.right, ray, hit);

	return hitLeft || hitRight;
}

// void BVH::refit() {
// 	if (this->tlas) return;
	
// 	refitTLAS(this->tlas);
// }

void BVH::deleteNode(BVHNode* p_node) {
	if (!p_node) return;

	deleteNode(p_node->left);
	deleteNode(p_node->right);

	delete p_node->leaf;
	delete p_node;
}
