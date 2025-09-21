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
	this->perspective_projection.m4[0] = 1.f / (aspect * tanHalfFov);
	this->perspective_projection.m4[5] = 1.f / tanHalfFov;
	this->perspective_projection.m4[10] = -(zFar + zNear) / (zFar - zNear);
	this->perspective_projection.m4[11] = -(2.f * zFar * zNear) / (zFar - zNear);
	this->perspective_projection.m4[14] = -1.f;

	std::cout << "set Perspective Projection Matrix:" << std::endl << this->perspective_projection << std::endl;
}

void Camera::setViewMatrix() {
	Vector3 o = this->basis.coord.getVector3();	// позиция камеры
	Vector3 f = this->basis.k.getVector3();	// .normalize();		// направление, куда смотрит камера
	Vector3 r = this->basis.i.getVector3();	// .normalize();		// право
	Vector3 u = this->basis.j.getVector3();	// .normalize();		// верх

	this->view_matrix = Matrix4(1.f);

	// row 0
	this->view_matrix.m4[0] = r.x;
	this->view_matrix.m4[1] = u.x;
	this->view_matrix.m4[2] = f.x;
	this->view_matrix.m4[3] = 0.f;

	// row 1
	this->view_matrix.m4[4] = r.y;
	this->view_matrix.m4[5] = u.y;
	this->view_matrix.m4[6] = f.y;
	this->view_matrix.m4[7] = 0.f;

	// row 2
	this->view_matrix.m4[ 8] = r.z;
	this->view_matrix.m4[ 9] = u.z;
	this->view_matrix.m4[10] = f.z;
	this->view_matrix.m4[11] = 0.f;

	// row 3
	this->view_matrix.m4[12] = -r.dot(o);
	this->view_matrix.m4[13] = -u.dot(o);
	this->view_matrix.m4[14] = -f.dot(o);
	this->view_matrix.m4[15] = 1.f;

	std::cout << "View Matrix:\n" << this->view_matrix << std::endl;
}

