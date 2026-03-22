#include <cmath>
#include "logger.hpp"
#include "camera.hpp"
#include "ray.hpp"

Camera::Camera(size_t& id_) : Object(id_)
{
	++id_;
	type = ObjectType::CAMERA;
	fovY = 0.f;
	aspect = 0.f;
	near = 0.f;
	far = 0.f;
	tanf_ = 0.f;
	view_matrix = glsl::mat4(1.f);
	projection_matrix = glsl::mat4(1.f);
	view_projection_matrix = glsl::mat4(1.f);
}

Camera::~Camera()
{}

Camera& Camera::operator=(const Camera& cam) {
	this->basis = cam.basis;
	this->fovY = cam.fovY;
	this->aspect = cam.aspect;
	this->near = cam.near;
	this->far = cam.far;
	this->tanf_ = cam.tanf_;
	this->orientation = cam.orientation;
	this->view_matrix = cam.view_matrix;
	this->projection_matrix = cam.projection_matrix;
	this->view_projection_matrix = cam.view_projection_matrix;
	this->frustum = cam.frustum;

	return *this;
}

void Camera::setFovY(float new_fovY) {
	if (new_fovY < FOV_MIN)
		this->fovY = FOV_MIN;
	else if (new_fovY > FOV_MAX)
		this->fovY = FOV_MAX;
	else
		this->fovY = new_fovY;
	tanf_ = tanf(this->fovY * .5f);
	this->setProjectionMatrix();
	Logger::log(DEBUG, "set fovY (rad): ", this->fovY);
}

// float Camera::getFovY() {
// 	return this->fovY;
// }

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

void Camera::setOrientation(glsl::quaternion q) {
	this->orientation = q;
}

void Camera::updateBasis() {
	basis.forward	= glsl::normalize(orientation.rotate(glsl::vec3(0, 0, -1)));
	basis.right		= glsl::normalize(orientation.rotate(glsl::vec3(1, 0, 0)));
	basis.up		= glsl::normalize(orientation.rotate(glsl::vec3(0, 1, 0)));
	// basis.forward	= glsl::normalize(orientation.rotate(basis.forward));
	// basis.right		= glsl::normalize(orientation.rotate(basis.right));
	// basis.up		= glsl::normalize(orientation.rotate(basis.up));
	this->setViewMatrix();
}

void Camera::yaw(float angle)
{
	glsl::quaternion q = glsl::angleAxis(angle, basis.up);
	orientation = normalize(q * orientation);
	this->updateBasis();
}

void Camera::pitch(float angle)
{
	glsl::quaternion q = glsl::angleAxis(angle, basis.right);
	orientation = normalize(q * orientation);
	this->updateBasis();
}

void Camera::roll(float angle)
{
	glsl::quaternion q = glsl::angleAxis(angle, basis.forward);
	orientation = normalize(q * orientation);
	this->updateBasis();
}

void Camera::setViewMatrix()
{
	glsl::vec3 e = this->basis.eye;
	glsl::vec3 r = this->basis.right;
	glsl::vec3 u = this->basis.up;
	glsl::vec3 f = this->basis.forward;

	/*
	|  Rx   Ux   -Fx   0 |
	|  Ry   Uy   -Fy   0 |
	|  Rz   Uz   -Fz   0 |
	| -dot(R,e) -dot(U,e) dot(F,e) 1 |
	*/

	// this->view_matrix[0] = glsl::vec4( r, 0 );
	// this->view_matrix[1] = glsl::vec4( u, 0 );
	// this->view_matrix[2] = glsl::vec4( -f, 0 );
	// this->view_matrix[3] = glsl::vec4( -glsl::dot(r,e), -glsl::dot(u,e), glsl::dot(f,e), 1 );
	
	// this->view_matrix[0] = glsl::vec4( r, -glsl::dot(r,e) );
	// this->view_matrix[1] = glsl::vec4( u, -glsl::dot(u,e) );
	// this->view_matrix[2] = glsl::vec4( -f, glsl::dot(f,e) );
	// this->view_matrix[3] = glsl::vec4( 0, 0, 0, 1 );

	/* Right hand - OpenGL-style
	|  R.x   R.y   R.z  -dot(R, eye) |
	|  U.x   U.y   U.z  -dot(U, eye) |
	| -F.x  -F.y  -F.z   dot(F, eye) |
	|   0	  0		0		1		 |
	*/

	this->view_matrix[0][0] = r.x;
	this->view_matrix[1][0] = r.y;
	this->view_matrix[2][0] = r.z;
	this->view_matrix[3][0] = -glsl::dot(r,e);

	this->view_matrix[0][1] = u.x;
	this->view_matrix[1][1] = u.y;
	this->view_matrix[2][1] = u.z;
	this->view_matrix[3][1] = -glsl::dot(u,e);

	this->view_matrix[0][2] = -f.x;
	this->view_matrix[1][2] = -f.y;
	this->view_matrix[2][2] = -f.z;
	this->view_matrix[3][2] = glsl::dot(f,e);

	this->view_matrix[0][3] = 0;
	this->view_matrix[1][3] = 0;
	this->view_matrix[2][3] = 0;
	this->view_matrix[3][3] = 1;

	glsl::vec4 v4 = this->view_matrix * glsl::vec4(f, 0);
	// v4 = this->view_matrix * glsl::vec4(r, 0);
	// v4 = this->view_matrix * glsl::vec4(u, 0);
	(void)v4;

	this->setMatrix();
}

void Camera::setProjectionMatrix(float znear, float zfar)
{
	this->near = znear;
	this->far = zfar;

	this->projection_matrix = glsl::mat4(0.f);
	this->projection_matrix[0][0] = 1.f / (aspect * tanf_);
	this->projection_matrix[1][1] = 1.f / tanf_;
	this->projection_matrix[2][2] = -(zfar + znear) / (zfar - znear);
	this->projection_matrix[2][3] = -1.f;
	this->projection_matrix[3][2] = -(2.f * zfar * znear) / (zfar - znear);

	this->setMatrix();
}

void Camera::setMatrix() {
	this->view_projection_matrix = this->projection_matrix * this->view_matrix;
	// std::cout << "view_matrix:" << view_matrix << std::endl;
	// std::cout << "projection_matrix:" << projection_matrix << std::endl;
	// std::cout << "view_projection_matrix:" << view_projection_matrix <<std::endl;
	this->frustum.buildWorldSpaceFrustum(
		this->tanf_,
		this->aspect,
		this->near,
		this->far,
		this->basis
	);
}

Ray Camera::generateRay(int px, int py, int width, int height) const
{
	float halfHeight = tanf_;
	float halfWidth  = halfHeight * aspect;

	float screenX = (2.f * (px + .5f) / width  - 1.f) * halfWidth;
	float screenY = (1.f - 2.f * (py + .5f) / height) * halfHeight;

	glsl::vec4 direction =
		glsl::vec4(
			basis.right * screenX +
			basis.up * screenY +
			basis.forward,
			0.f);

	direction = glsl::normalize(direction);

	return Ray{ glsl::vec4(basis.eye, 1.f), direction };
}
