#pragma once

#include "object.hpp"

class Light : public Object
{
private:
public:
	float ratio = 0.f;
	
	Light(size_t&);
	virtual ~Light();
};
