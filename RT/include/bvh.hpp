#pragma once

#include <vector>
#include "GLSL/glsl.hpp"
#include "vector_i.hpp"

class Shape;

struct AABB {
	glsl::vec4 min;
	glsl::vec4 max;
	std::vector<glsl::vec4> verteces_w;
	std::vector<glsl::vec4> verteces_c;
	std::vector<glsl::vec4> verteces_pm;
	std::vector<VectorI4> verteces_i;

	AABB() {}

	AABB(const glsl::vec4& mi, const glsl::vec4& ma)
		: min(mi), max(ma) {}

	glsl::vec4 center() const {
		return (min + max) * 0.5f;
	}

	glsl::vec4 size() const {
		return max - min;
	}

	void expand(const AABB& other) {
		min = min.min(other.min);
        max = max.max(other.max);

		// min.x = std::min(min.x, other.min.x);
		// min.y = std::min(min.y, other.min.y);
		// min.z = std::min(min.z, other.min.z);

		// max.x = std::max(max.x, other.max.x);
		// max.y = std::max(max.y, other.max.y);
		// max.z = std::max(max.z, other.max.z);
	}

	// Расширение AABB одной вершиной
    void expand(const glsl::vec4& v) {
        min = min.min(v);
        max = max.max(v);
    }
};

// struct MeshBVHNode {
//     AABB aabb;
//     MeshBVHNode* left  = nullptr;
//     MeshBVHNode* right = nullptr;

//     // Leaf = диапазон треугольников (индексы в mesh)
//     size_t start = 0;
//     size_t count = 0;
// };

// struct BVHNode {
//     AABB aabb;
//     BVHNode* left;
//     BVHNode* right;
//     Shape* shape = nullptr;
// 	MeshBVHNode* meshBVH = nullptr;

//     bool isLeaf() const { return shape != nullptr; }
// };

// struct MeshLeaf : BVHLeaf {
// 	size_t firstTri;
// 	size_t triCount;
// };

struct BVHLeaf {
	virtual ~BVHLeaf() {}
};

struct ObjectLeaf : BVHLeaf {
	Shape* shape = nullptr;

	ObjectLeaf(Shape* s) : shape(s) {}
};

struct MeshLeaf : BVHLeaf {
	size_t firstTri;
	size_t triCount;

	MeshLeaf(size_t first, size_t count)
		: firstTri(first), triCount(count) {}
};

struct BVHNode {
	AABB aabb;
	BVHNode* left = nullptr;
	BVHNode* right = nullptr;
	BVHLeaf* leaf = nullptr;

	BVHNode() : left(nullptr), right(nullptr), leaf(nullptr) {}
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

class BVH
{
public:
	BVHNode* root;

    BVH();
    virtual ~BVH();

    void build(std::vector<Shape*>&);
	void transform(glsl::mat4&, glsl::mat4&);
    void refit();
    void drawDebug() const;

private:
    void deleteNode(BVHNode*);
};
