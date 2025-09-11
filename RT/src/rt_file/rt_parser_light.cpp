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
	AmbianceLight* p_element = new AmbianceLight();

	// Get ratio
	p_element->ratio = getFlat(line_s);
	if (p_element->ratio == NAN) {
		delete p_element;
		return false;
	}

	// Get color
	if (!getColor(p_element->color, line_s)) {
		delete p_element;
		return false;
	}

	if (!line_s.eof()) {
		delete p_element;
		return false;
	}

	parser.rt_file.objects.push_back(p_element);
	Logger::log(DEBUG, "Create ambiance light - OK");
	return true;
}

bool RT_Parser::createDirectLight(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create direct light");
	DirectLight* p_element = new DirectLight();

	// Get coordinates
	if (!getCoord(p_element->coord, line_s)) {
		delete p_element;
		return false;
	}

	// Get ratio
	p_element->ratio = getFlat(line_s);
	if (p_element->ratio == NAN) {
		delete p_element;
		return false;
	}

	// Get color
	if (!getColor(p_element->color, line_s)) {
		delete p_element;
		return false;
	}

	if (!line_s.eof()) {
		delete p_element;
		return false;
	}

	parser.rt_file.objects.push_back(p_element);
	Logger::log(DEBUG, "Create direct light - OK");
	return true;
}

bool RT_Parser::createParallelLight(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create parallel light");
	ParallelLight* p_element = new ParallelLight();

	// Get coordinates
	if (!getCoord(p_element->coord, line_s)) {
		delete p_element;
		return false;
	}

	// Get basis
	if (!getBasis(p_element->basis, line_s)) {
		delete p_element;
		return false;
	}

	// Get ratio
	p_element->ratio = getFlat(line_s);
	if (p_element->ratio == NAN) {
		delete p_element;
		return false;
	}

	// Get color
	if (!getColor(p_element->color, line_s)) {
		delete p_element;
		return false;
	}

	if (!line_s.eof()) {
		delete p_element;
		return false;
	}

	parser.rt_file.objects.push_back(p_element);
	Logger::log(DEBUG, "Create parallel light - OK");
	return true;
}
