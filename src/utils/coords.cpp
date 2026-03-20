#include "utils.hpp"

void vec_vec4_transform(glsl::mat4& transform_matrix, std::vector<glsl::vec4>& src_vertices, std::vector<glsl::vec4>& dst_vertices) {
	if (src_vertices.size() == 0) return;

	dst_vertices.clear();

	std::vector<glsl::vec4>::iterator it = src_vertices.begin();
	for (; it != src_vertices.end(); ++it)
		dst_vertices.push_back(transform_matrix * *it);
}

inline VectorI4 getScreenCoords_(glsl::vec4& v, int width, int height) {
	glsl::vec3 ndc = {
		v.x / v.w,
		v.y / v.w,
		v.z / v.w
	};
	return VectorI4(
		static_cast<int>(round((ndc.x + 1) * 0.5f * width)),
		static_cast<int>(round((1 - ndc.y) * 0.5f * height)),
		static_cast<int>(round(v.z > 0 ? 1 : -1))
	);
};

void getScreenCoords(std::vector<glsl::vec4>& src_vertices, std::vector<VectorI4>& dst_vertices, int width, int height) {
	if (src_vertices.size() == 0) return;

	dst_vertices.clear();
	
	std::vector<glsl::vec4>::iterator it = src_vertices.begin();
	for (; it != src_vertices.end(); ++it)
		dst_vertices.push_back(getScreenCoords_(*it, width, height));
}
