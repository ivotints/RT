#pragma once

#include "object.hpp"
#include "matrix4.hpp"

class Camera : public Object
{
private:
public:
	Matrix4 perspective_projection;
	Matrix4 view_matrix;

	float angle = 0.f;

	Camera();
	~Camera();

	void setPerspectiveProjection(float = 70.f, float = WIDTH/HEIGHT, float = .1f, float = 100.f);
	void setViewMatrix();
};
