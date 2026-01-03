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

	virtual void setViewMatrix() = 0;
	virtual void setProjectionMatrix(float, float = .1f, float = 100.f) = 0;
	void setMatrix();

	virtual void moveForward(float) = 0;
	virtual void moveBackward(float) = 0;
	virtual void moveRight(float) = 0;
	virtual void moveLeft(float) = 0;
};
