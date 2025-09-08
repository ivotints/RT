#include "rt_file.hpp"

RT_File::RT_File()
{}

RT_File::~RT_File()
{
	std::vector<Object*>::iterator it = this->objects.begin();
	for (; it != this->objects.end(); ++it)
		delete *it;
}
