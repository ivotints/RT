#include <cstdio>
#include <fstream>
#include <sstream>
#include "utils.hpp"
#include "rt_parser.hpp"
#include "rt_parser_utils.hpp"
#include "logger.hpp"
#include "camera.hpp"

bool RT_Parser::createCamera(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create camera");
	Camera* p_element = new Camera();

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

	p_element->angle = getFlat(line_s);
	if (p_element->angle == NAN) {
		delete p_element;
		return false;
	}
	
	if (!line_s.eof()) {
		delete p_element;
		return false;
	}

	parser.rt_file.objects.push_back(p_element);
	Logger::log(DEBUG, "Create camera - OK");
	return true;
}

bool RT_Parser::createPlane(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create plane");
	(void)line_s;
	(void)parser;

	Logger::log(DEBUG, "Create plane - OK");
	return true;
}
