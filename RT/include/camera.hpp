#pragma once

#include "object.hpp"

class Camera : public Object
{
private:
public:
	glsl::vec3 forward;
	float fovY;
	glsl::mat4 view_matrix;
	glsl::mat4 projection_matrix;
	glsl::mat4 view_projection_matrix;

	Camera();
	virtual ~Camera();

	// void Perspective(float, float = 1.f, float = 200.f);
	// void Frustum(float, float, float, float, float, float);
	virtual void setViewMatrix() = 0;
	virtual void setProjectionMatrix(float, float = .1f, float = 100.f) = 0;
	void setMatrix();

	virtual void moveForward(float) = 0;
	virtual void moveBackward(float) = 0;
	virtual void moveRight(float) = 0;
	virtual void moveLeft(float) = 0;
};
