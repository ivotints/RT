#include <algorithm>
#include "shape.hpp"
#include "app_window.hpp"
#include "logger.hpp"
#include "utils.hpp"
#include "bvh.hpp"

inline BVHNode* buildMeshBVH(
	const std::vector<glsl::vec4>& vertices,
	const std::vector<VectorI3>& triangles,
	std::vector<uint32_t>& triIndices,
	size_t start,
	size_t count,
	size_t maxLeafTris = 4)
{
	if (count == 0)
		return nullptr;

	BVHNode* node = new BVHNode();

	// AABB
	node->aabb.reset();
	for (size_t i = 0; i < count; ++i) {
		const VectorI3& t = triangles[triIndices[start + i]];
		node->aabb.expand(vertices[t.x]);
		node->aabb.expand(vertices[t.y]);
		node->aabb.expand(vertices[t.z]);
	}

	if (count <= maxLeafTris) {
		node->leaf = new MeshLeaf(start, count);
		return node;
	}

	// split axis
	glsl::vec4 size = node->aabb.max - node->aabb.min;
	int axis = (size.y > size.x) ? ((size.y > size.z) ? 1 : 2)
								 : ((size.x > size.z) ? 0 : 2);

	std::sort(triIndices.begin() + start,
			  triIndices.begin() + start + count,
			  [&](uint32_t a, uint32_t b) {
				  auto ca = (vertices[triangles[a].x][axis] +
							 vertices[triangles[a].y][axis] +
							 vertices[triangles[a].z][axis]) / 3.0f;
				  auto cb = (vertices[triangles[b].x][axis] +
							 vertices[triangles[b].y][axis] +
							 vertices[triangles[b].z][axis]) / 3.0f;
				  return ca < cb;
			  });

	size_t mid = count / 2;

	node->left  = buildMeshBVH(vertices, triangles, triIndices, start, mid, maxLeafTris);
	node->right = buildMeshBVH(vertices, triangles, triIndices, start + mid, count - mid, maxLeafTris);

	return node;
}

void refitMeshBVH(
	BVHNode* p_node,
	const std::vector<glsl::vec4>& vertices,
	const std::vector<VectorI3>& triangles,
	std::vector<uint32_t>& triIndices)
{
	if (!p_node)
		return;

	// Leaf node
	if (p_node->leaf) {
		p_node->aabb.reset();

		size_t start = ((MeshLeaf*)p_node->leaf)->start;
		size_t count = ((MeshLeaf*)p_node->leaf)->count;

		for (size_t i = 0; i < count; ++i) {
			const VectorI3& tri = triangles[triIndices[start + i]];

			p_node->aabb.expand(vertices[tri.x]);
			p_node->aabb.expand(vertices[tri.y]);
			p_node->aabb.expand(vertices[tri.z]);
		}
		return;
	}

	// Internal node
	refitMeshBVH(p_node->left,  vertices, triangles, triIndices);
	refitMeshBVH(p_node->right, vertices, triangles, triIndices);

	p_node->aabb = p_node->left->aabb;
	p_node->aabb.expand(p_node->right->aabb);
}

Shape::Shape()
{}

Shape::~Shape()
{
	BVH::deleteNode(this->blas);
}

void Shape::transform() {
	if (this->type == ObjectType::PLANE ||
		this->vertices.empty())
		return;

	glsl::mat4 m4;
    m4[0] = glsl::vec4(basis.i, 0.f);       // right
    m4[1] = glsl::vec4(basis.j, 0.f);       // up
    m4[2] = glsl::vec4(basis.k, 0.f);       // forward
    m4[3] = glsl::vec4(basis.coord, 1.f);   // position

	vec_vec4_transform(m4, this->vertices, this->vertices_w);
	if (this->blas)
		refitMeshBVH(
			this->blas,
			this->vertices_w,
			this->mesh,
			this->triIndices
		);
	else
		this->createBLAS();
}

void Shape::createBLAS() {
	if (this->blas)
		BVH::deleteNode(this->blas);

	this->triIndices.clear();
	this->triIndices.resize(this->mesh.size());
	for (uint32_t i = 0; i < this->mesh.size(); ++i)
		this->triIndices[i] = i;

	this->blas = buildMeshBVH(
		this->vertices_w,
		this->mesh,
		this->triIndices,
		0,
		this->mesh.size()
	);
}

// void Shape::updateAABB() {
// 	if (vertices_w.empty())
// 		return;

// 	std::vector<glsl::vec4>::iterator it = this->vertices_w.begin();
// 	glsl::vec4 min = *it;
// 	min.w = 0.f;
// 	glsl::vec4 max = min;

// 	for (; it != this->vertices_w.end(); ++it) {
// 		min = min.min(*it);
// 		max = max.max(*it);
// 	}

// 	this->aabb.min = min;
// 	this->aabb.max = max;
// 	getAABBVertices(this->aabb, this->aabb.verteces_w);
// }

// void Shape::deleteNode(BVHNode* p_node) {
// 	if (!p_node) return;

// 	this->deleteNode(p_node->left);
// 	this->deleteNode(p_node->right);

// 	delete p_node->leaf;
// 	delete p_node;
// }
