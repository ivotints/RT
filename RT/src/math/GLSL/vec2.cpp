#include "glsl.hpp"

namespace glsl {
	inline vec2 vec2::operator*(const mat2 m) const {
		return vec2(dot(*this, m.data_v[0]), dot(*this, m.data_v[1]));
	}
}
