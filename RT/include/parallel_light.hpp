#pragma once

#include "light.hpp"

class ParallelLight : public Light
{
private:
public:
	ParallelLight(size_t&);
	virtual ~ParallelLight();
};
