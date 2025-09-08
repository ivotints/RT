#pragma once

#include <string>
#include "rt_file.hpp"

class RT_Parser
{
private:
	RT_File rt_file;
public:
	RT_Parser(RT_File&);
	~RT_Parser();

	bool read(std::string);
};
