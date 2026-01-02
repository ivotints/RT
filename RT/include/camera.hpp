#pragma once

#include "object.hpp"

class Camera : public Object
{
private:
public:
	glsl::vec3 forward;
	float fovY;
	glsl::mat4 view_matrix;
	glsl::mat4 perspective_matrix;

	Camera();
	virtual ~Camera();

	void setViewMatrix(glsl::mat4&);
	void setPerspectiveMatrix(glsl::mat4&);
	void setMatrices();
	// void Perspective(float, float = 1.f, float = 200.f);
	// void Frustum(float, float, float, float, float, float);
	virtual glsl::mat4 createViewMatrix() = 0;
	virtual glsl::mat4 createPerspectiveMatrix(float, float = .1f, float = 100.f) = 0;

	virtual void moveForward(float) = 0;
	virtual void moveBackward(float) = 0;
	virtual void moveRight(float) = 0;
	virtual void moveLeft(float) = 0;
};
