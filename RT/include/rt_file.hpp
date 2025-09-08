#pragma once

#include <vector>
#include "object.hpp"

class RT_File
{
private:
public:
	std::vector<Object*> objects;

	RT_File();
	~RT_File();
};
