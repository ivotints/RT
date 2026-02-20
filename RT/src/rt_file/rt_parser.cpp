#include <cstdio>
#include <fstream>
#include <sstream>
#include "rt_parser.hpp"
#include "utils.hpp"
#include "logger.hpp"
// #include "camera.hpp"
// #include "light.hpp"
// #include "shape.hpp"

RT_Parser::RT_Parser(World& _world) : world(_world)
{
	// old rt file
	this->map_str_f["C"] = &RT_Parser::createCamera;
	this->map_str_f["A"] = &RT_Parser::createAmbianceLight;
	this->map_str_f["L"] = &RT_Parser::createDirectLight;
	this->map_str_f["pl"] = &RT_Parser::createPlane;
	this->map_str_f["sp"] = &RT_Parser::createSphereShape;
	this->map_str_f["cy"] = &RT_Parser::createCylinderShape;
	// new rt file
	this->map_str_f["_pl_"] = &RT_Parser::createPlaneNew;
	this->map_str_f["_sp_"] = &RT_Parser::createSphereShapeNew;
	this->map_str_f["_cy_"] = &RT_Parser::createCylinderShapeNew;
	this->map_str_f["_PL_"] = &RT_Parser::createParallelLight;
	this->map_str_f["_co_"] = &RT_Parser::createConeShape;
	this->map_str_f["_cu_"] = &RT_Parser::createCubeShape;
	this->map_str_f["_py_"] = &RT_Parser::createPyramidShape;
	this->map_str_f["_hs_"] = &RT_Parser::createHalfSphereShape;

}

RT_Parser::~RT_Parser()
{
	if (this->file.is_open())
		this->file.close();
}

bool RT_Parser::open(std::string file_name) {
	this->file.open(file_name);
	if (!this->file.is_open()) {
		Logger::log(ERROR, "Unable to open file", file_name.c_str());
		return false;
	}
	Logger::log(INFO, "Open file", file_name.c_str());
	return true;
}

bool RT_Parser::read() {
	std::string line, word;
	bool (* Func)(std::map<ObjectGroup, size_t>&, std::stringstream&, RT_Parser&);

	while (std::getline(this->file, line)) {
		Logger::log(DEBUG, "Line", line.c_str());
		space(line);
		trim(line);
		Logger::log(DEBUG, "Line (space & trim)", line.c_str());
		
		std::stringstream line_s(line);
		std::getline(line_s, word, ' ');
		trim(word);
		if (word.empty() || word[0] == '#')
			continue;
		Logger::log(DEBUG, "Oject type is", word.c_str());
		Func = this->map_str_f[word];
		if (!Func) {
			Logger::log(ERROR, "Object function not found");
			return false;
		}
		if (!Func(world.objectCounters , line_s, *this)) {
			Logger::log(ERROR, "Object bad format");
			return false;
		}
	}
	return true;
}
