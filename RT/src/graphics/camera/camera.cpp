#include <cmath>
#include "camera.hpp"

Camera::Camera()
{
	this->type = ObjectType::CAMERA;
}

Camera::~Camera()
{}

void Camera::setMatrix() {
	this->view_projection_matrix = this->projection_matrix * view_matrix;
}
