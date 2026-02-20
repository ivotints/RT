#pragma once

#include <string>
#include <fstream>
#include <map>
#include "rt.hpp"
#include "world.hpp"

class RT_Parser
{
private:
public:
	std::ifstream file;
	World& world;
	std::map<std::string, bool (*)(std::map<ObjectGroup, size_t>&, std::stringstream&, RT_Parser&)> map_str_f;

	RT_Parser(World&);
	virtual ~RT_Parser();

	bool open(std::string);
	bool read();

	static bool createCamera(std::map<ObjectGroup, size_t> &, std::stringstream&, RT_Parser&);
	static bool createPlane(std::map<ObjectGroup, size_t> &, std::stringstream&, RT_Parser&);
	static bool createAmbianceLight(std::map<ObjectGroup, size_t> &, std::stringstream&, RT_Parser&);
	static bool createDirectLight(std::map<ObjectGroup, size_t> &, std::stringstream&, RT_Parser&);
	static bool createSphereShape(std::map<ObjectGroup, size_t> &, std::stringstream&, RT_Parser&);
	static bool createCylinderShape(std::map<ObjectGroup, size_t> &, std::stringstream&, RT_Parser&);

	static bool createParallelLight(std::map<ObjectGroup, size_t> &, std::stringstream&, RT_Parser&);
	static bool createPlaneNew(std::map<ObjectGroup, size_t> &, std::stringstream&, RT_Parser&);
	static bool createSphereShapeNew(std::map<ObjectGroup, size_t> &, std::stringstream&, RT_Parser&);
	static bool createCylinderShapeNew(std::map<ObjectGroup, size_t> &, std::stringstream&, RT_Parser&);
	static bool createConeShape(std::map<ObjectGroup, size_t> &, std::stringstream&, RT_Parser&);
	static bool createCubeShape(std::map<ObjectGroup, size_t> &, std::stringstream&, RT_Parser&);
	static bool createPyramidShape(std::map<ObjectGroup, size_t> &, std::stringstream&, RT_Parser&);
	static bool createHalfSphereShape(std::map<ObjectGroup, size_t> &, std::stringstream&, RT_Parser&);
};
