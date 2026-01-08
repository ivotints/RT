#pragma once

#include "object.hpp"
#include "frustrum.hpp"

class Camera : public Object
{
private:
public:
	glsl::vec3 forward;
	float fovY;
	glsl::mat4 view_matrix;
	glsl::mat4 projection_matrix;
	glsl::mat4 view_projection_matrix;
	Frustum frustum;

	Camera();
	virtual ~Camera();

	virtual void setViewMatrix();
	virtual void setProjectionMatrix(float, float = .1f, float = 100.f);
	void setMatrix();
};
