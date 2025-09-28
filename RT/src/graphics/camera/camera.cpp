#include <cmath>
#include "camera.hpp"

Camera::Camera()
{
	this->type = ObjectType::CAMERA;
}

Camera::~Camera()
{}

void Camera::Perspective(float aspect, float zNear, float zFar) {
	float top    = zNear * tan(glsl::radians(this->fovY));
	float bottom = -top;
	float right  = top * aspect;
	float left   = -right;
	Frustum(left, right, bottom, top, zNear, zFar);
}

void Camera::Frustum(float l, float r, float b, float t, float n, float f) {
	this->perspective_projection = glsl::mat4();
	this->perspective_projection[0][0] =  2 * n / (r - l);
	this->perspective_projection[1][1] =  2 * n / (t - b);
	this->perspective_projection[2][0] =  (r + l) / (r - l);
	this->perspective_projection[2][1] =  (t + b) / (t - b);
	this->perspective_projection[2][2] = -(f + n) / (f - n);
	this->perspective_projection[2][3] = -1;
	this->perspective_projection[3][2] = -(2 * f * n) / (f - n);
	this->perspective_projection[3][3] =  0;
	std::cout << "set Perspective Projection Matrix:" << std::endl << this->perspective_projection;
}

// void Camera::setPerspectiveProjection(float aspect, float zNear, float zFar) {
// 	float fovY_Rad = this->fovY * (M_PI / 180.f);
// 	float tanHalfFov = std::tan(fovY_Rad * .5f);
// 	this->perspective_projection = Matrix4();
// 	this->perspective_projection.m4[0] = 1.f / (aspect * tanHalfFov);
// 	this->perspective_projection.m4[5] = 1.f / tanHalfFov;
// 	this->perspective_projection.m4[10] = -(zFar + zNear) / (zFar - zNear);
// 	this->perspective_projection.m4[11] = -(2.f * zFar * zNear) / (zFar - zNear);
// 	this->perspective_projection.m4[14] = -1.f;

// 	std::cout << "set Perspective Projection Matrix:" << std::endl << this->perspective_projection << std::endl;
// }

void Camera::setViewMatrix() {
	glsl::vec4 o = this->basis.coord;	// позиция камеры
	glsl::vec4 f = this->basis.k;		// .normalize();		// направление, куда смотрит камера
	glsl::vec4 r = this->basis.i;		// .normalize();		// право
	glsl::vec4 u = this->basis.j;		// .normalize();		// верх

	this->view_matrix = glsl::mat4(1.f);

	this->view_matrix[0] = r;
	this->view_matrix[0][3] = -glsl::dot(r, o);
	this->view_matrix[1] = u;
	this->view_matrix[1][3] = -glsl::dot(u, o);
	this->view_matrix[2] = f;
	this->view_matrix[2][3] = -glsl::dot(f, o);
	this->view_matrix[3] = glsl::vec4(0.f, 0.f, 0.f, 1.f);
	std::cout << "set View Matrix:\n" << this->view_matrix;
}

