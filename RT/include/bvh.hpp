#pragma once

#include <vector>
#include <cstdint>
#include "GLSL/glsl.hpp"
#include "vector_i.hpp"

class Shape;

struct AABB {
	glsl::vec4 min;
	glsl::vec4 max;
	std::vector<glsl::vec4> verteces_w;
	// std::vector<glsl::vec4> verteces_c;
	// std::vector<glsl::vec4> verteces_pm;
	// std::vector<VectorI4> verteces_i;

	AABB() {}

	AABB(const glsl::vec4& mi, const glsl::vec4& ma)
		: min(mi), max(ma) {}

	void reset() {
		min = glsl::vec4( FLT_MAX,  FLT_MAX,  FLT_MAX, 1.0f);
		max = glsl::vec4(-FLT_MAX, -FLT_MAX, -FLT_MAX, 1.0f);
	}

	glsl::vec4 center() const {
		return (min + max) * 0.5f;
	}

	glsl::vec4 size() const {
		return max - min;
	}

	void expand(const AABB& other) {
		min = min.min(other.min);
		max = max.max(other.max);
	}

	// Расширение AABB одной вершиной
	void expand(const glsl::vec4& v) {
		min = min.min(v);
		max = max.max(v);
	}
};

struct BVHLeaf {
	virtual ~BVHLeaf() {}
};

struct ObjectLeaf : BVHLeaf {
	Shape* shape = nullptr;

	ObjectLeaf(Shape* s) : shape(s) {}
};

struct MeshLeaf : BVHLeaf {
	size_t start;
	size_t count;

	MeshLeaf(size_t start_, size_t count_)
		: start(start_), count(count_) {}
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
	BVHNode* tlas = nullptr; // Top Level Acceleration Structure (BVH)

	BVH();
	virtual ~BVH();

	void build(std::vector<Shape*>&);
	// void transform(glsl::mat4&, glsl::mat4&);
	void refit();
	void drawDebug() const;
	static void deleteNode(BVHNode*);

private:
};
