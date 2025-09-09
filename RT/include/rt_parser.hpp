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
	std::map<std::string, bool (*)(std::stringstream&, RT_Parser&)> map_str_f;

	RT_Parser(RT_File&);
	~RT_Parser();

	bool open(std::string);
	bool read();

	static std::vector<float> getOneFlat(std::stringstream&);
	static std::vector<float> getThreeFlat(std::stringstream&);

	static bool createCamera(std::stringstream&, RT_Parser&);

	static bool createAmbianceLight(std::stringstream&, RT_Parser&);
	static bool createDirectLight(std::stringstream&, RT_Parser&);
	static bool createParallelLight(std::stringstream&, RT_Parser&);
};
