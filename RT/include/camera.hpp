#pragma once

#include "object.hpp"

class Camera : public Object
{
private:
public:
	float angle = 0.f;

	Camera();
	~Camera();
};
