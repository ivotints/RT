#include "GLSL/types.hpp"
#include "GLSL/vec4.hpp"

glsl::vec4 test_v4(glsl::vec4 v4) {
	// glsl::vec4f v4f;
	// glsl::vec4d v4d;
	// v4f = v4f + 4;
	// v4d = v4d + v4;
	// (void)v4f;
	// (void)v4d;
	return v4 + 4;
}
