#pragma once

#include "object.hpp"
#include "frustrum.hpp"

class Camera : public Object
{
private:
	float fovY;
	float aspect;
	float near;
	float far;
public:
	glsl::vec3 forward;
	glsl::mat4 view_matrix;
	glsl::mat4 projection_matrix;
	glsl::mat4 view_projection_matrix;
	Frustum frustum;

	Camera();
	virtual ~Camera();

	void setFovY(float);
	float getFovY();
	void incFovY(float = .5f);
	void decFovY(float = .5f);
	void setAspect(float);
	void setViewMatrix();
	void setProjectionMatrix(float = .1f, float = 300.f);
	void setMatrix();
};
