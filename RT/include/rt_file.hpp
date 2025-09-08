#pragma once

#include <vector>
#include "shape.hpp"

class rt_file
{
private:
	std::vector<Shape> emelents;
public:
	rt_file();
	~rt_file();
};
