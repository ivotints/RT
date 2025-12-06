#include <cmath>
#include "camera.hpp"

Camera::Camera()
{
	this->type = ObjectType::CAMERA;
}

Camera::~Camera()
{}

void Camera::Perspective(float aspect, float zNear, float zFar) {
	float top = zNear * tan(glsl::radians(this->fovY));
	float bottom = -top;
	float right  = top * aspect;
	float left   = -right;
	Frustum(left, right, bottom, top, zNear, zFar);
}

void Camera::Frustum(float l, float r, float b, float t, float n, float f) {
	glsl::mat4& M = this->perspective_projection;
	M = glsl::mat4(0.0f);

	M[0][0] =  2 * n / (r - l);
	M[1][1] =  2 * n / (t - b);

	M[2][0] =  (r + l) / (r - l);
	M[2][1] =  (t + b) / (t - b);
	M[2][2] = -(f + n) / (f - n);
	M[2][3] = -1;

	M[3][2] = -(2 * f * n) / (f - n);

	std::cout << "set Perspective Projection Matrix:" << std::endl << M;
}

void Camera::setViewMatrix() {
	glsl::vec3 o = this->basis.coord;  // позиция камеры
	glsl::vec3 f = glsl::normalize(this->basis.k);	  // forward (куда смотрит камера)
	glsl::vec3 r = glsl::normalize(this->basis.i);	  // right
	glsl::vec3 u = glsl::normalize(this->basis.j);	  // up

	glsl::mat4& M = this->view_matrix;
	M = glsl::mat4(1.f);

	M[0] = glsl::vec4(r, 0.0f);
	M[1] = glsl::vec4(u, 0.0f);
	M[2] = glsl::vec4(-f, 0.0f);	// ← важно: минус!

	M[0][3] = -glsl::dot(r, o);
	M[1][3] = -glsl::dot(u, o);
	M[2][3] =  glsl::dot(f, o);	// ← знак соответствует -f выше

	M[3] = glsl::vec4(0.f, 0.f, 0.f, 1.f);

	std::cout << "set View Matrix:" << std::endl << M;
}
