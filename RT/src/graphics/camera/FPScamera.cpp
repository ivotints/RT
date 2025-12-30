#include "FPScamera.hpp"

FPSCamera::FPSCamera(glsl::vec3 startPos, float startYaw, float startPitch)
	: yaw(startYaw),
		pitch(startPitch),
		speed(25.f),
		sensitivity(.1f)
{
	basis.coord = startPos;
	updateVectors();
}

FPSCamera::~FPSCamera()
{}

void FPSCamera::moveForward(float dt) {
	basis.coord += forward * speed * dt;
}

void FPSCamera::moveBackward(float dt) {
	basis.coord -= forward * speed * dt;
}

void FPSCamera::moveRight(float dt) {
	basis.coord += right   * speed * dt;
}

void FPSCamera::moveLeft(float dt) {
	basis.coord -= right   * speed * dt;
}

// Обработка мыши
void FPSCamera::rotate(float dx, float dy)
{
	yaw   += dx * sensitivity;
	pitch += dy * sensitivity;

	// Ограничиваем наклон, чтобы камера не переворачивалась
	if (pitch >  89.f) pitch = 89.f;
	if (pitch < -89.f) pitch = -89.f;

	updateVectors();
}

// Получение view-матрицы
glsl::mat4 FPSCamera::createViewMatrix()
{
	glsl::vec3 f = normalize(forward);
	glsl::vec3 r = normalize(cross(f, glsl::vec3(0,1,0)));
	glsl::vec3 u = cross(r, f);

	glsl::mat4 view = glsl::mat4(0);
	view[0] = glsl::vec4( r, 0 );
	view[1] = glsl::vec4( u, 0 );
	view[2] = glsl::vec4( -f, 0 );
	view[3] = glsl::vec4( -glsl::dot(r,basis.coord), -glsl::dot(u,basis.coord), glsl::dot(f,basis.coord), 1 );

	return view;
}

glsl::mat4 FPSCamera::createPerspectiveMatrix(float aspect, float znear, float zfar)
{
	glsl::mat4 M;
	M = glsl::mat4(0.f);

	float t = tan(glsl::radians(this->fovY) * .5f);

	M[0][0] = 1.f / (aspect * t);
	M[1][1] = 1.f / t;
	M[2][2] = -(zfar + znear) / (zfar - znear);
	M[2][3] = -1.f;
	M[3][2] = -(2.f * zfar * znear) / (zfar - znear);

	return M;
}

void FPSCamera::updateVectors()
{
	// Перевод углов в радианы
	float yawRad   = glsl::radians(yaw);
	float pitchRad = glsl::radians(pitch);

	// Пересчёт направления
	glsl::vec3 f;
	f.x = cos(pitchRad) * cos(yawRad);
	f.y = sin(pitchRad);
	f.z = cos(pitchRad) * sin(yawRad);
	forward = glsl::normalize(f);

	// Право и вверх
	glsl::vec3 worldUp = glsl::vec3(0.0f, 1.0f, 0.0f);
	right = glsl::normalize(glsl::cross(forward, worldUp));
	up	= glsl::normalize(glsl::cross(right, forward));
}
