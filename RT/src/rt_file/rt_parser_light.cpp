#include <cstdio>
#include <fstream>
#include <sstream>
#include "rt_parser.hpp"
#include "utils.hpp"
#include "logger.hpp"
#include "rt_parser_utils.hpp"
#include "ambiance_light.hpp"
#include "parallel_light.hpp"
#include "direct_light.hpp"

bool RT_Parser::createAmbianceLight(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create ambiance light");
	AmbianceLight* p_light = new AmbianceLight();

	// Get ratio
	p_light->ratio = getFlat(line_s);
	if (p_light->ratio == NAN) {
		delete p_light;
		return false;
	}

	// Get color
	if (!getColor(p_light->color, line_s)) {
		delete p_light;
		return false;
	}

	if (!line_s.eof()) {
		delete p_light;
		return false;
	}

	parser.world.lights.push_back(p_light);
	Logger::log(DEBUG, "Create ambiance light - OK");
	return true;
}

bool RT_Parser::createDirectLight(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create direct light");
	DirectLight* p_light = new DirectLight();

	// Get coordinates
	if (!getVector4_Point(p_light->basis.coord, line_s)) {
		delete p_light;
		return false;
	}

	// Get ratio
	p_light->ratio = getFlat(line_s);
	if (p_light->ratio == NAN) {
		delete p_light;
		return false;
	}

	// Get color
	if (!getColor(p_light->color, line_s)) {
		delete p_light;
		return false;
	}

	if (!line_s.eof()) {
		delete p_light;
		return false;
	}

	parser.world.lights.push_back(p_light);
	Logger::log(DEBUG, "Create direct light - OK");
	return true;
}

bool RT_Parser::createParallelLight(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create parallel light");
	ParallelLight* p_light = new ParallelLight();

	// Get coordinates
	if (!getVector4_Point(p_light->basis.coord, line_s)) {
		delete p_light;
		return false;
	}

	// Get basis
	if (!getUpBasis(p_light->basis, line_s)) {
		delete p_light;
		return false;
	}

	// Get ratio
	p_light->ratio = getFlat(line_s);
	if (p_light->ratio == NAN) {
		delete p_light;
		return false;
	}

	// Get color
	if (!getColor(p_light->color, line_s)) {
		delete p_light;
		return false;
	}

	if (!line_s.eof()) {
		delete p_light;
		return false;
	}

	parser.world.lights.push_back(p_light);
	Logger::log(DEBUG, "Create parallel light - OK");
	return true;
}
