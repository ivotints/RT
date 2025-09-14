#include "rt_file.hpp"

RT_File::RT_File(Scene& _scene)
	: scene(_scene)
{}

RT_File::~RT_File()
{}

bool RT_File::build()
{
	return true;
}
