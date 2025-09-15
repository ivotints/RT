#pragma once

#include "object.hpp"
#include "matrix4.hpp"

class Camera : public Object
{
private:
public:
	Matrix4 perspective_projection;
	Matrix4 look_at;

	float angle = 0.f;

	Camera();
	~Camera();

	// Perspective projection matrix
	static Matrix4 perspective(float, float = 70.f, float = .1f, float = 100.f);
	// LookAt view matrix
	static Matrix4 lookAt(const Vector4&, const Vector4&, const Vector4&);


};
