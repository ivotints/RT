#include "utils.hpp"
#include "app_window.hpp"

inline VectorI4 getScreenCoords_(glsl::vec4& v) {
	glsl::vec3 ndc = {
		v.x / v.w,
		v.y / v.w,
		v.z / v.w
	};
	return VectorI4(
		static_cast<int>(round((ndc.x + 1) * 0.5f * AppWindow::width)),
		static_cast<int>(round((1 - ndc.y) * 0.5f * AppWindow::height)),
		static_cast<int>(round(v.z > 0 ? 1 : -1))
	);
};

void transform(glsl::mat4& m_transform, std::vector<glsl::vec4>& src_vertices, std::vector<glsl::vec4>& dst_vertices) {
	if (src_vertices.size() == 0) return;

	dst_vertices.clear();

	std::vector<glsl::vec4>::iterator it = src_vertices.begin();
	for (; it != src_vertices.end(); ++it)
		dst_vertices.push_back(m_transform * *it);
}

void getScreenCoords(std::vector<glsl::vec4>& src_vertices, std::vector<VectorI4>& dst_vertices) {
	if (src_vertices.size() == 0) return;

	dst_vertices.clear();
	
	std::vector<glsl::vec4>::iterator it = src_vertices.begin();
	for (; it != src_vertices.end(); ++it)
		dst_vertices.push_back(getScreenCoords_(*it));
}
