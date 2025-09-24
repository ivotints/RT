#include "glsl.hpp"

namespace glsl {
	inline vec4 vec4::operator*(const mat4 m) const {
		return vec4(dot(*this, m.data_v[0]), dot(*this, m.data_v[1]), dot(*this, m.data_v[2]), dot(*this, m.data_v[3]));
	}
}
