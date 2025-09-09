#pragma once

#include <string>
#include <fstream>
#include <map>
#include "rt_file.hpp"

class RT_Parser
{
private:
public:
	std::ifstream file;
	RT_File rt_file;
	std::map<std::string, bool (*)(std::string)> map_str_f;

	RT_Parser(RT_File&);
	~RT_Parser();

	bool open(std::string);
	bool read();
	static bool camera(std::string);
};
