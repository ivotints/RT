#pragma once

#include <vector>
#include <cstdint>
#include "aabb.hpp"
#include "frustrum.hpp"
#include "vector_i.hpp"
#include "rt_renderer.hpp"
#include "ray.hpp"

class Shape;

struct BVHLeaf {
	const size_t shapeIndex;

	BVHLeaf(size_t _shapeIndex) : shapeIndex(_shapeIndex) {}
	virtual ~BVHLeaf() {}
};

struct ShapeLeaf : BVHLeaf {
	ShapeLeaf(size_t _shapeIndex) : BVHLeaf(_shapeIndex) {}
};

struct MeshLeaf : BVHLeaf {
	size_t idx;
	size_t start;
	size_t count;

	MeshLeaf(const size_t shapeIndex_, size_t start_, size_t count_, size_t& next_idx)
		: BVHLeaf(shapeIndex_), start(start_), count(count_)
	{
		idx = next_idx;
		++next_idx;
	}
};

struct BVHNode {
	AABB aabb;
	BVHNode* left = nullptr;
	BVHNode* right = nullptr;
	BVHLeaf* leaf = nullptr;

	BVHNode() : left(nullptr), right(nullptr), leaf(nullptr) {}
	size_t getFeafs() {
		size_t counter = 0;
		if (leaf)
			++counter;
		if (left)
			counter += left->getFeafs();
		if (right)
			counter += right->getFeafs();
		return counter;
	}
};

inline void getAABBVertices(const AABB& box, std::vector<glsl::vec4>& outVerts) {
	const glsl::vec4& min = box.min;
	const glsl::vec4& max = box.max;

	outVerts.clear();
	outVerts.push_back({min.x, min.y, min.z, 1});
	outVerts.push_back({max.x, min.y, min.z, 1});
	outVerts.push_back({max.x, max.y, min.z, 1});
	outVerts.push_back({min.x, max.y, min.z, 1});

	outVerts.push_back({min.x, min.y, max.z, 1});
	outVerts.push_back({max.x, min.y, max.z, 1});
	outVerts.push_back({max.x, max.y, max.z, 1});
	outVerts.push_back({min.x, max.y, max.z, 1});
}

const int edges[12][2] = {
	{0,1},{1,2},{2,3},{3,0}, // нижняя грань
	{4,5},{5,6},{6,7},{7,4}, // верхняя грань
	{0,4},{1,5},{2,6},{3,7}  // вертикальные рёбра
};

void traverseTLAS(const BVHNode*, AppWindow*);

class World;
class Shape;

class BVH
{
public:
	const World* world;
	BVHNode* tlas = nullptr; // Top Level Acceleration Structure (BVH)

	BVH(World*);
	virtual ~BVH();

	void build(std::vector<Shape*>&, std::vector<size_t>&);
	// void transform(glsl::mat4&, glsl::mat4&);
	// void refit();

	bool intersectTLAS(const Ray&, Hit&);
	bool intersectTLASNode(const BVHNode&, const Ray&, Hit&);
	bool intersectBLAS(Shape*, const Ray&, Hit&);
	bool intersectBLASNode(Shape*, const BVHNode&, const Ray&, Hit&) const;

	static void deleteNode(BVHNode*);

private:
};
