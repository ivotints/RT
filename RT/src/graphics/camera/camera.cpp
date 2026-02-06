#include <cmath>
#include "camera.hpp"

Camera::Camera()
{
	type = ObjectType::CAMERA;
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

void Camera::setRot(glsl::quaternion q) {
	this->rot = q;
}

// void Camera::setYaw(float new_yaw) {
// 	this->yaw = new_yaw;
// }

// void Camera::setPitch(float new_pitch) {
// 	this->pitch = new_pitch;
// }

// void Camera::addYaw(float dYaw) {
// 	this->yaw += dYaw;
// }

// void Camera::addPitch(float dPitch) {
// 	this->pitch += dPitch;
// }

void Camera::updateBasis() {
	basis.forward = glsl::normalize(rot.rotate(glsl::vec3(0, 0, -1)));
    basis.right   = glsl::normalize(rot.rotate(glsl::vec3(1, 0, 0)));
    basis.up      = glsl::normalize(rot.rotate(glsl::vec3(0, 1, 0)));
	this->setMatrix();
	// basis.forward = glsl::normalize(glsl::vec3(
    //     cos(pitch) * sin(yaw),
    //     sin(pitch),
    //     cos(pitch) * cos(yaw)
    // ));

    // basis.right = glsl::normalize(glsl::cross(glsl::vec3(0,1,0), basis.forward));
    // basis.up = glsl::cross(basis.forward, basis.right);
}

void Camera::yaw(float angle)
{
    glsl::quaternion q = glsl::fromAxisAngle(glsl::vec3(0,1,0), angle);
    this->rot = glsl::normalize(q * rot);
	this->updateBasis();
}

void Camera::pitch(float angle)
{
    glsl::vec3 localRight = rot.rotate(glsl::vec3(1,0,0));
    glsl::quaternion q = glsl::fromAxisAngle(localRight, angle);
    rot = glsl::normalize(q * rot);
	this->updateBasis();
}

void Camera::roll(float angle)
{
    glsl::vec3 localForward = rot.rotate(glsl::vec3(0,0,-1));
    glsl::quaternion q = glsl::fromAxisAngle(localForward, angle);
    rot = glsl::normalize(q * rot);
	this->updateBasis();
}

void Camera::setViewMatrix()
{
	/* Right hand - OpenGL-style
	|  R.x   R.y   R.z  -dot(R, eye) |
	|  U.x   U.y   U.z  -dot(U, eye) |
	| -F.x  -F.y  -F.z   dot(F, eye) |
	|   0     0     0        1       |
	*/

	glsl::vec3 e = this->basis.eye;
	glsl::vec3 r = this->basis.right;
	glsl::vec3 u = this->basis.up;
	glsl::vec3 f = this->basis.forward;

	this->view_matrix[0] = glsl::vec4( r, 0 );
	this->view_matrix[1] = glsl::vec4( u, 0 );
	this->view_matrix[2] = glsl::vec4( -f, 0 );
	this->view_matrix[3] = glsl::vec4( -glsl::dot(r,e), -glsl::dot(u,e), glsl::dot(f,e), 1 );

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
	this->view_projection_matrix = this->projection_matrix * this->view_matrix;
	this->frustum.buildWorldSpaceFrustum(
		this->fovY,
		this->aspect,
		this->near,
		this->far,
		this->basis
	);
}
