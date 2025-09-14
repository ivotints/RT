#pragma once

#include <vector>
#include <map>
#include "rt.hpp"

class RT_File
{
private:
public:
	Scene& scene;

	RT_File(Scene&);
	~RT_File();

	bool build();
};
