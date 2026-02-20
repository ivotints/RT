#include <algorithm>
#include "shape.hpp"
#include "app_window.hpp"
#include "logger.hpp"
#include "utils.hpp"
#include "bvh.hpp"

inline BVHNode* buildMeshBVH(
	const size_t shapeId,
	const std::vector<glsl::vec4>& vertices,
	const std::vector<VectorI3>& triangles,
	std::vector<size_t>& triIndices,
	size_t start,
	size_t count,
	size_t& next_idx,
	size_t maxLeafTris = 16)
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
		node->leaf = new MeshLeaf(shapeId, start, count, next_idx);
		return node;
	}

	// split axis
	glsl::vec4 size = node->aabb.max - node->aabb.min;
	int axis = (size.y > size.x) ? ((size.y > size.z) ? 1 : 2) : ((size.x > size.z) ? 0 : 2);

	auto centroid = [&](uint32_t idx)
	{
		const auto& t = triangles[idx];
		return (vertices[t.x][axis] +
				vertices[t.y][axis] +
				vertices[t.z][axis]) * (1.f / 3.f);
	};

	std::sort(triIndices.begin() + start,
		triIndices.begin() + start + count,
		[&](uint32_t a, uint32_t b)
		{
			return centroid(a) < centroid(b);
		}
	);

	// std::sort(triIndices.begin() + start,
	// 	triIndices.begin() + start + count,
	// 	[&](uint32_t a, uint32_t b) {
	// 	  auto ca = (vertices[triangles[a].x][axis] +
	// 		vertices[triangles[a].y][axis] +
	// 		vertices[triangles[a].z][axis]) / 3.f;
	// 	  auto cb = (vertices[triangles[b].x][axis] +
	// 		vertices[triangles[b].y][axis] +
	// 		vertices[triangles[b].z][axis]) / 3.f;
	// 	  return ca < cb;
	// 	}
	// );

	size_t mid = count / 2;

	node->left  = buildMeshBVH(shapeId, vertices, triangles, triIndices, start, mid, next_idx, maxLeafTris);
	node->right = buildMeshBVH(shapeId, vertices, triangles, triIndices, start + mid, count - mid, next_idx, maxLeafTris);

	return node;
}

void refitMeshBVH(
	BVHNode* p_node,
	const std::vector<glsl::vec4>& vertices,
	const std::vector<VectorI3>& triangles,
	std::vector<size_t>& triIndices)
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

Shape::Shape(size_t& id_) : Object(id_)
{
}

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
	vec_vec4_transform(m4, this->normals, this->normals_w);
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

	size_t next_idx = 0;
	this->blas = buildMeshBVH(
		this->id,
		this->vertices_w,
		this->mesh,
		this->triIndices,
		0,
		this->mesh.size(),
		next_idx
	);
}

bool Shape::intersectTriangle(size_t triIdx, const Ray& ray, Hit& hit)
{
	const auto& tri = mesh[triIdx];

	// вершины в vec4
	const glsl::vec4& v0 = vertices[tri.x];
	const glsl::vec4& v1 = vertices[tri.y];
	const glsl::vec4& v2 = vertices[tri.z];

	// edge = v1 - v0 и v2 - v0
	const glsl::vec4 edge1 = v1 - v0;
	const glsl::vec4 edge2 = v2 - v0;

	// cross pvec = ray.dir × edge2 (только xyz)
	const glsl::vec3 pvec = glsl::cross(glsl::vec3(ray.direction), glsl::vec3(edge2));
	const float det = glsl::dot(glsl::vec3(edge1), pvec);

	if (std::abs(det) < EPS_GEOM)
		return false;

	const float invDet = 1.0f / det;

	const glsl::vec3 tvec = glsl::vec3(ray.origin - v0);
	const float u = glsl::dot(tvec, pvec) * invDet;
	if (u < 0.f || u > 1.f)
		return false;

	const glsl::vec3 qvec = glsl::cross(tvec, glsl::vec3(edge1));
	const float v = glsl::dot(glsl::vec3(ray.direction), qvec) * invDet;
	if (v < 0.f || u + v > 1.f)
		return false;

	const float t = glsl::dot(glsl::vec3(edge2), qvec) * invDet;
	if (t <= 0.f || t >= hit.t)
		return false;

	// обновляем hit
	hit.t = t;
	hit.shape = this;
	hit.meshIndex = triIdx;
	hit.normal = glsl::vec4(glsl::normalize(glsl::cross(glsl::vec3(edge1), glsl::vec3(edge2))), 0.f);

	return true;
}
