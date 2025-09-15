#include "camera.hpp"

Camera::Camera()
{
	this->type = ObjectType::CAMERA;
}

Camera::~Camera()
{}

Matrix4 Camera::perspective(float fovY, float aspect, float zNear, float zFar) {
	Matrix4 result(0.f);
	float fovY_Rad = fovY * (M_PI / 180.f);
	float tanHalfFov = std::tan(fovY_Rad * .5f);
	result(0,0) = 1.f / (aspect * tanHalfFov);
	result(1,1) = 1.f / tanHalfFov;
	result(2,2) = -(zFar + zNear) / (zFar - zNear);
	result(2,3) = -(2.f * zFar * zNear) / (zFar - zNear);
	result(3,2) = -1.f;
	return result;
}

Matrix4 Camera::lookAt(const Vector4& eye, const Vector4& target, const Vector4& up) {
	Vector4 f = (target - eye).normalize();
	Vector4 r = f.getVector3().cross(up.getVector3()).normalize().getVector4_Direction();
	Vector4 u = r.getVector3().cross(f.getVector3()).getVector4_Direction();
	Matrix4 result(1.f);
	result(0,0) = r.x;	result(0,1) = r.y;	result(0,2) = r.z;	result(0,3) = -r.dot(eye);
	result(1,0) = u.x;	result(1,1) = u.y;	result(1,2) = u.z;	result(1,3) = -u.dot(eye);
	result(2,0) = -f.x;	result(2,1) = -f.y;	result(2,2) = -f.z;	result(2,3) =  f.dot(eye);
	result(3,0) = 0.f;	result(3,1) = 0.f;	result(3,2) = 0.f;	result(3,3) = 1.f;
	return result;
}
