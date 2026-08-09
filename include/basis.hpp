#pragma once

#include "GLSL/glsl.hpp"
#include "graphics.hpp"

class Basis
{
private:
public:
	// union {
	// 	struct { glsl::vec3 coord, i, j, k; };
	// 	struct { glsl::vec3 eye, right, up, forward; };
	// };
	
	glsl::vec3 coord;
	glsl::vec3 i;
	glsl::vec3 j;
	glsl::vec3 k;

	glsl::vec3& eye;
	glsl::vec3& right;
	glsl::vec3& up;
	glsl::vec3& forward;

	Basis();
	Basis(float, float, float);
	Basis(glsl::vec3&);
	Basis(glsl::vec3);
	Basis(float, float, float, glsl::vec3&);
	virtual ~Basis();
	Basis& operator=(const Basis&);

	void CreateFromUp(const glsl::vec3&);
	void CreateFromForward(const glsl::vec3&);
};

std::ostream&	operator<<(std::ostream& out, const Basis& basis);