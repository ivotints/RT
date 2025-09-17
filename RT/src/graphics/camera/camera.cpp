#include "camera.hpp"

Camera::Camera()
{
	this->type = ObjectType::CAMERA;
}

Camera::~Camera()
{}

void Camera::setPerspectiveProjection(float fovY, float aspect, float zNear, float zFar) {
	float fovY_Rad = fovY * (M_PI / 180.f);
	float tanHalfFov = std::tan(fovY_Rad * .5f);
	this->perspective_projection = Matrix4();
	this->perspective_projection(0,0) = 1.f / (aspect * tanHalfFov);
	this->perspective_projection(1,1) = 1.f / tanHalfFov;
	this->perspective_projection(2,2) = -(zFar + zNear) / (zFar - zNear);
	this->perspective_projection(2,3) = -(2.f * zFar * zNear) / (zFar - zNear);
	this->perspective_projection(3,2) = -1.f;
}

void Camera::setViewMatrix() {
    Vector4 eye    = this->basis.coord;					// позиция камеры
    Vector4 target = this->basis.coord - this->basis.k;	// точка куда смотрим
    Vector4 up     = this->basis.j;						// вверх камеры
	Vector4 f = (target - eye).normalize();
	Vector4 r = f.getVector3().cross(up.getVector3()).normalize().getVector4_Direction();
	Vector4 u = r.getVector3().cross(f.getVector3()).getVector4_Direction();
	this->view_matrix = Matrix4(1.f);
	this->view_matrix(0,0) = r.x;	this->view_matrix(0,1) = r.y;	this->view_matrix(0,2) = r.z;	this->view_matrix(0,3) = -r.dot(eye);
	this->view_matrix(1,0) = u.x;	this->view_matrix(1,1) = u.y;	this->view_matrix(1,2) = u.z;	this->view_matrix(1,3) = -u.dot(eye);
	this->view_matrix(2,0) = -f.x;	this->view_matrix(2,1) = -f.y;	this->view_matrix(2,2) = -f.z;	this->view_matrix(2,3) =  f.dot(eye);
	this->view_matrix(3,0) = 0.f;	this->view_matrix(3,1) = 0.f;	this->view_matrix(3,2) = 0.f;	this->view_matrix(3,3) = 1.f;
}
