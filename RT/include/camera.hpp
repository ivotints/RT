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
	// float yaw;
    // float pitch;
	glsl::quaternion rot;
public:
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
	void setRot(glsl::quaternion);
	// void setYaw(float);
	// void addYaw(float);
    // void setPitch(float);
	// void addPitch(float);
	void yaw(float);
	void pitch(float);
	void roll(float);
	void updateBasis();
	void setViewMatrix();
	void setProjectionMatrix(float = .1f, float = 300.f);
	void setMatrix();
};
