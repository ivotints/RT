#include <cmath>
#include "camera.hpp"

Camera::Camera()
{
	this->type = ObjectType::CAMERA;
}

Camera::~Camera()
{}

void Camera::setViewMatrix(glsl::mat4& M) {
	this->view_matrix = M;
}

void Camera::setPerspectiveMatrix(glsl::mat4& M) {
	this->perspective_matrix = M;
}

// void Camera::Perspective(float aspect, float zNear, float zFar) {
// 	float top = zNear * tan(glsl::radians(this->fovY));
// 	float bottom = -top;
// 	float right  = top * aspect;
// 	float left   = -right;
// 	Frustum(left, right, bottom, top, zNear, zFar);
// }

// void Camera::Frustum(float l, float r, float b, float t, float n, float f) {
// 	glsl::mat4& M = this->perspective_matrix;
// 	M = glsl::mat4(0.0f);

// 	M[0][0] =  2 * n / (r - l);
// 	M[1][1] =  2 * n / (t - b);

// 	M[2][0] =  (r + l) / (r - l);
// 	M[2][1] =  (t + b) / (t - b);
// 	M[2][2] = -(f + n) / (f - n);
// 	M[2][3] = -1;

// 	M[3][2] = -(2 * f * n) / (f - n);

// 	std::cout << "set Perspective Projection Matrix:" << std::endl << M;
// }
