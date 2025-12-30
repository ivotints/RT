#pragma once

#include "GLSL/glsl.hpp"
#include "graphics.hpp"
#include "camera.hpp"

class FPSCamera : public Camera
{
public:
	float yaw;		// горизонтальный поворот, в градусах
	float pitch;	// вертикальный наклон, в градусах
	float speed;
	float sensitivity;
	glsl::vec3 forward;

	FPSCamera(glsl::vec3 = glsl::vec3(0.0f, 0.0f, 3.0f), 
			  float = -90.0f,
			  float = 0.0f);

	virtual ~FPSCamera();

	// Обработка движения (WASD)
	void moveForward(float);
	void moveBackward(float);
	void moveRight(float);
	void moveLeft(float);

	// Обработка мыши
	void rotate(float, float);

	// Получение view-матрицы
	glsl::mat4 createViewMatrix();
	glsl::mat4 createPerspectiveMatrix(float, float = .1f, float = 100.f);
private:
	glsl::vec3 right;
	glsl::vec3 up;

	void updateVectors();
};
