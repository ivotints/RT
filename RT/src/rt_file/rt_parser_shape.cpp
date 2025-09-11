#include <cstdio>
#include <fstream>
#include <sstream>
#include "rt_parser.hpp"
#include "logger.hpp"
#include "utils.hpp"
#include "rt_parser_utils.hpp"
#include "sphere.hpp"

bool RT_Parser::createSphereShape(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create sphere shape");
	Sphere* p_element = new Sphere;

	// Get coordinates
	if (!getCoord(p_element->coord, line_s)) {
		delete p_element;
		return false;
	}

	// Get radius
	p_element->radius = getFlat(line_s);
	if (p_element->radius == NAN) {
		delete p_element;
		return false;
	}
	p_element->radius *= .5f;

	// get color
	if (!getColor(p_element->color, line_s)) {
		delete p_element;
		return false;
	}

	if (line_s.eof()) {
		parser.rt_file.objects.push_back(p_element);
		Logger::log(DEBUG, "Create sphere shape (miniRT) - OK");
		return true;
	}

	// Get basis
	if (!getBasis(p_element->basis, line_s)) {
		delete p_element;
		return false;
	}

	if (!line_s.eof()) {
		delete p_element;
		return false;
	}

	parser.rt_file.objects.push_back(p_element);
	Logger::log(DEBUG, "Create sphere shape (RT) - OK");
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

bool RT_Parser::createHalfSphereShape(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create half-sphere shape");
	(void)line_s;
	(void)parser;
	return true;
}

