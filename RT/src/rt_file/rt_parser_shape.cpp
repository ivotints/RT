#include <cstdio>
#include <fstream>
#include <sstream>
#include "rt_parser.hpp"
#include "utils.hpp"
#include "logger.hpp"
#include "shape.hpp"

bool RT_Parser::createSphereShape(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create sphere shape");
	(void)line_s;
	(void)parser;
	return true;
}

bool RT_Parser::createCylinderShape(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create cylinder shape");
	(void)line_s;
	(void)parser;
	return true;
}

bool RT_Parser::createConeShape(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create cone shape");
	(void)line_s;
	(void)parser;
	return true;
}

bool RT_Parser::createCubeShape(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create cube shape");
	(void)line_s;
	(void)parser;
	return true;
}

bool RT_Parser::createPyramidShape(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create pyramid shape");
	(void)line_s;
	(void)parser;
	return true;
}

bool RT_Parser::createHemisphereShape(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create hemisphere shape");
	(void)line_s;
	(void)parser;
	return true;
}

