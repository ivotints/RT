#pragma once

#include "object.hpp"

class Light : public Object
{
private:
public:
	float radius = 1.f;
	float ratio = 0.f;

	float influenceRadius;
	// float referenceDistance;

	Color color = Color(255, 255, 255, 255);
	
	Light(size_t&);
	virtual ~Light();
};
