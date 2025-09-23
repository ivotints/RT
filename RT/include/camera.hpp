#pragma once

#include "object.hpp"
#include "matrix4.hpp"

class Camera : public Object
{
private:
public:
	Vector4 forward;
	Matrix4 perspective_projection;
	Matrix4 view_matrix;

	float fovY;

	Camera();
	~Camera();

	void Perspective(float, float = .1f, float = 500.f);
	void Frustum(float, float, float, float, float, float);

	void setPerspectiveProjection(float = WIDTH/HEIGHT, float = .01f, float = 80.f);
	void setViewMatrix();
};
