#include "glsl.hpp"

namespace glsl {
	inline vec3 vec3::operator*(const mat3 m) const {
		return vec3(dot(*this, m.data_v[0]), dot(*this, m.data_v[1]), dot(*this, m.data_v[2]));
	}
}
