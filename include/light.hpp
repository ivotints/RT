#pragma once

#include "object.hpp"

class Light : public Object
{
private:
public:
	float ratio = 0.f;
	Color color = Color(255, 255, 255, 255);
	
	Light(size_t&);
	virtual ~Light();
};
