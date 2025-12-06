#pragma once

#include "object.hpp"

class Camera : public Object
{
private:
public:
	glsl::vec4 forward;
	glsl::mat4 perspective_projection;
	glsl::mat4 view_matrix;

	float fovY;

	Camera();
	~Camera();

	void Perspective(float, float = 1.f, float = 1000.f);
	void Frustum(float, float, float, float, float, float);
	void setViewMatrix();
};
