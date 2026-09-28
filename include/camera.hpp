#pragma once

#include "object.hpp"
#include "frustrum.hpp"

// 0°30' in RAD
#define FOV_SPET 0.008726646259971648f

// 5° in RAD
#define FOV_MIN 0.08726646259971647f

// // 10° in RAD
// #define FOV_MIN 0.17453292519943295f

// 90° in RAD
#define FOV_MAX 1.5707963267948966f

// // 120° in RAD
// #define FOV_MAX 2.0943951023931953f

class Ray;

class Camera : public Object
{
private:
	float fovY;
	float aspect;
	float near;
	float far;
	float tanf_;
	glsl::quaternion orientation;
public:
	glsl::mat4 view_matrix;
	glsl::mat4 projection_matrix;
	glsl::mat4 view_projection_matrix;
	Frustum frustum;

	Camera(size_t&);
	virtual ~Camera();
	Camera& operator=(const Camera&);

	void setFovY(float);
	// float getFovY();
	void incFovY(float = FOV_SPET);
	void decFovY(float = FOV_SPET);
	void setAspect(float);
	void setOrientation(glsl::quaternion);
	void yaw(float);
	void pitch(float);
	void roll(float);
	void updateBasis();
	void setViewMatrix();
	void setProjectionMatrix(float = .5f, float = 1500.f);
	void setMatrix();
	Ray generateRay(int, int, int, int) const;
};
