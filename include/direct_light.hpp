#pragma once

#include "light.hpp"

class DirectLight : public Light
{
private:
public:
	DirectLight(size_t&);
	~DirectLight();
};
