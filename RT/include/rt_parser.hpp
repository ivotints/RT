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
	RT_File& rt_file;
	std::map<std::string, bool (*)(std::stringstream&, RT_Parser&)> map_str_f;

	RT_Parser(RT_File&);
	~RT_Parser();

	bool open(std::string);
	bool read();

	static bool createCamera(std::stringstream&, RT_Parser&);
	static bool createPlane(std::stringstream&, RT_Parser&);
	static bool createAmbianceLight(std::stringstream&, RT_Parser&);
	static bool createDirectLight(std::stringstream&, RT_Parser&);
	static bool createSphereShape(std::stringstream&, RT_Parser&);
	static bool createCylinderShape(std::stringstream&, RT_Parser&);

	static bool createParallelLight(std::stringstream&, RT_Parser&);
	static bool createPlaneNew(std::stringstream&, RT_Parser&);
	static bool createSphereShapeNew(std::stringstream&, RT_Parser&);
	static bool createCylinderShapeNew(std::stringstream&, RT_Parser&);
	static bool createConeShape(std::stringstream&, RT_Parser&);
	static bool createCubeShape(std::stringstream&, RT_Parser&);
	static bool createPyramidShape(std::stringstream&, RT_Parser&);
	static bool createHalfSphereShape(std::stringstream&, RT_Parser&);
};
