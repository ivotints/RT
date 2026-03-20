#pragma once

#include "light.hpp"

class AmbianceLight : public Light
{
private:
public:
	AmbianceLight(size_t&);
	virtual ~AmbianceLight();
};
