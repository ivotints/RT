#include <cmath>
#include "camera.hpp"

Camera::Camera()
{
	this->type = ObjectType::CAMERA;
	aspect = 0.f;
}

Camera::~Camera()
{}

void Camera::setFovY(float new_fovY) {
	if (new_fovY < .5f)
		this->fovY = .5f;
	else if (new_fovY > 179.5f)
		this->fovY = 179.5f;
	else
		this->fovY = new_fovY;
	this->setProjectionMatrix();
	std::cout << "fovY: " << this->fovY << std::endl;
}

float Camera::getFovY() {
	return this->fovY;
}

void Camera::incFovY(float plus_fovY) {
	this->setFovY(this->fovY + plus_fovY);
}

void Camera::decFovY(float minus_fovY) {
	this->setFovY(this->fovY - minus_fovY);
}

void Camera::setAspect(float new_aspect) {
	this->aspect = new_aspect;
	this->setProjectionMatrix();
}

void Camera::setViewMatrix()
{
	// glsl::vec3 f = normalize(forward);
	// glsl::vec3 r = normalize(cross(f, glsl::vec3(0,1,0)));
	// glsl::vec3 u = cross(r, f);

	glsl::vec3 f = this->basis.k;
	glsl::vec3 r = this->basis.i;
	glsl::vec3 u = this->basis.j;

	this->view_matrix[0] = glsl::vec4( r, 0 );
	this->view_matrix[1] = glsl::vec4( u, 0 );
	this->view_matrix[2] = glsl::vec4( -f, 0 );
	this->view_matrix[3] = glsl::vec4( -glsl::dot(r,basis.coord), -glsl::dot(u,basis.coord), glsl::dot(f,basis.coord), 1 );

	this->setMatrix();
}

void Camera::setProjectionMatrix(float znear, float zfar)
{
	this->near = znear;
	this->far = zfar;
	float t = tan(glsl::radians(this->fovY) * .5f);

	this->projection_matrix = glsl::mat4(0.f);
	this->projection_matrix[0][0] = 1.f / (aspect * t);
	this->projection_matrix[1][1] = 1.f / t;
	this->projection_matrix[2][2] = -(zfar + znear) / (zfar - znear);
	this->projection_matrix[2][3] = -1.f;
	this->projection_matrix[3][2] = -(2.f * zfar * znear) / (zfar - znear);

	this->setMatrix();
}

void Camera::setMatrix() {
	this->view_projection_matrix = this->projection_matrix * view_matrix;
	this->frustum.buildWorldSpaceFrustum(
		this->fovY,
		this->aspect,
		this->near,
		this->far,
		this->basis
	);
}
