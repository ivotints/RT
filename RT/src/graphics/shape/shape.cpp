#include <algorithm>
#include "shape.hpp"
#include "app_window.hpp"
#include "logger.hpp"
#include "utils.hpp"
#include "bvh.hpp"

inline BVHNode* buildMeshBVH(
	const size_t shapeId,
	const std::vector<glsl::vec4>& vertices_w,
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
		node->aabb.expand(vertices_w[t.x]);
		node->aabb.expand(vertices_w[t.y]);
		node->aabb.expand(vertices_w[t.z]);
	}

	if (count <= maxLeafTris) {
		node->leaf = new MeshLeaf(shapeId, start, count, next_idx);
		return node;
	}

	// split axis
	glsl::vec4 size = node->aabb.max - node->aabb.min;
	int axis = (size.y > size.x) ? ((size.y > size.z) ? 1 : 2) : ((size.x > size.z) ? 0 : 2);

	auto centroid = [&](size_t idx)
	{
		const auto& t = triangles[idx];
		return (vertices_w[t.x][axis] +
				vertices_w[t.y][axis] +
				vertices_w[t.z][axis]) * (1.f / 3.f);
	};

	std::sort(triIndices.begin() + start,
		triIndices.begin() + start + count,
		[&](size_t a, size_t b)
		{
			return centroid(a) < centroid(b);
		}
	);

	size_t mid = count / 2;

	node->left  = buildMeshBVH(shapeId, vertices_w, triangles, triIndices, start, mid, next_idx, maxLeafTris);
	node->right = buildMeshBVH(shapeId, vertices_w, triangles, triIndices, start + mid, count - mid, next_idx, maxLeafTris);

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
	m4[0] = glsl::vec4(basis.i, 0.f);		// right
	m4[1] = glsl::vec4(basis.j, 0.f);		// up
	m4[2] = glsl::vec4(basis.k, 0.f);		// forward
	m4[3] = glsl::vec4(basis.coord, 1.f);	// position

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
	for (size_t i = 0; i < this->mesh.size(); ++i)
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
/*
	const auto& tri = mesh[triIdx];

	const glsl::vec3& p0 = vertices[tri.x];
	const glsl::vec3& p1 = vertices[tri.y];
	const glsl::vec3& p2 = vertices[tri.z];

	const glsl::vec3 O = glsl::vec3(ray.origin);
	const glsl::vec3 D = glsl::vec3(ray.direction);

	const glsl::vec3 edge1 = p1 - p0;
	const glsl::vec3 edge2 = p2 - p0;

	const glsl::vec3 pvec = glsl::cross(D, edge2);
	const float det = glsl::dot(edge1, pvec);

	if (det > -EPS_GEOM && det < EPS_GEOM)
		return false;

	const float invDet = 1.f / det;

	const glsl::vec3 tvec = O - p0;
	const float u = glsl::dot(tvec, pvec) * invDet;
	
	if (u < -EPS_GEOM || u > 1.f + EPS_GEOM)
		return false;

	const glsl::vec3 qvec = glsl::cross(tvec, edge1);
	const float v = glsl::dot(D, qvec) * invDet;
	if (v < -EPS_GEOM || u + v > 1.f + EPS_GEOM)
		return false;

	const float t = glsl::dot(edge2, qvec) * invDet;

	if (t <= EPS_GEOM || t >= hit.t)
		return false;

	hit.ishited = true;

	return true;
*/
///*
	
	const VectorI3& tri = mesh[triIndices[triIdx]];

	const glsl::vec4& v0 = vertices_w[tri.x];
	const glsl::vec4& v1 = vertices_w[tri.y];
	const glsl::vec4& v2 = vertices_w[tri.z];

	const glsl::vec3 O = glsl::vec3(ray.origin);
	const glsl::vec3 D = glsl::vec3(ray.direction);

	const glsl::vec3 p0 = glsl::vec3(v0);
	const glsl::vec3 p1 = glsl::vec3(v1);
	const glsl::vec3 p2 = glsl::vec3(v2);

	const glsl::vec3 edge1 = p1 - p0;
	const glsl::vec3 edge2 = p2 - p0;

	const glsl::vec3 pvec = glsl::cross(D, edge2);
	const float det = glsl::dot(edge1, pvec);

	// 🔹 Backface culling (включить если нужно)
	// if (det < EPS_GEOM) return false;

	// if (std::abs(det) < EPS_GEOM)
	if (det > -EPS_GEOM && det < EPS_GEOM)
		return false;

	const float invDet = 1.f / det;

	const glsl::vec3 tvec = O - p0;
	const float u = glsl::dot(tvec, pvec) * invDet;
	if (u < 0.f || u > 1.f)
		return false;

	const glsl::vec3 qvec = glsl::cross(tvec, edge1);
	const float v = glsl::dot(D, qvec) * invDet;
	if (v < 0.f || u + v > 1.f)
		return false;

	const float t = glsl::dot(edge2, qvec) * invDet;

	if (t <= EPS_GEOM || t >= hit.t)
		return false;

	// ================================
	//		ОБНОВЛЕНИЕ HIT
	// ================================

	hit.ishited = true;
	hit.t = t;
	hit.u = u;
	hit.v = v;
	hit.shape = this;
	hit.meshIndex = triIdx;

	// 🔹 Барицентрические веса
	const float w = 1.f - u - v;

	// -----------------------------
	// Smooth normal interpolation
	// -----------------------------
	if (!normals.empty())
	{
		const glsl::vec3 n0 = glsl::vec3(normals[tri.x]);
		const glsl::vec3 n1 = glsl::vec3(normals[tri.y]);
		const glsl::vec3 n2 = glsl::vec3(normals[tri.z]);

		glsl::vec3 interpolatedNormal =
			n0 * w + n1 * u + n2 * v;

		hit.normal = glsl::vec4(glsl::normalize(interpolatedNormal), 0.f);
	}
	else
	{
		// fallback — face normal
		glsl::vec3 faceNormal =
			glsl::normalize(glsl::cross(edge1, edge2));

		hit.normal = glsl::vec4(faceNormal, 0.f);
	}

	// // -----------------------------
	// // UV interpolation
	// // -----------------------------
	// if (!texcoords.empty())
	// {
	//	const glsl::vec2& uv0 = texcoords[tri.x];
	//	const glsl::vec2& uv1 = texcoords[tri.y];
	//	const glsl::vec2& uv2 = texcoords[tri.z];

	//	hit.uv = uv0 * w + uv1 * u + uv2 * v;
	// }

	Logger::log(DEBUG, "Intersect triangle", hit.normal);
	return true;
//*/
}

bool Shape::save() {
	std::string path = SHAPE_LIB_PATH;
	path.append(std::to_string(type));

	saveVector(vertices, path + SHAPE_LIB_VERTICES_FILE_NAME);
	saveVector(normals, path + SHAPE_LIB_NORMALS_FILE_NAME);
	saveVector(mesh, path + SHAPE_LIB_MESH_FILE_NAME);

	return true;
}

bool Shape::load() {
	std::string path = SHAPE_LIB_PATH;
	path.append(std::to_string(type));

	loadVector(vertices, path + SHAPE_LIB_VERTICES_FILE_NAME);
	loadVector(normals, path + SHAPE_LIB_NORMALS_FILE_NAME);
	loadVector(mesh, path + SHAPE_LIB_MESH_FILE_NAME);

	return true;
	return true;
}

bool Shape::save(const std::string&) {
	return true;
}

bool Shape::load(const std::string&) {
	return true;
}
