#include <cstdio>
#include <fstream>
#include <sstream>
#include "rt_parser.hpp"
#include "logger.hpp"
#include "utils.hpp"
#include "rt_parser_utils.hpp"
#include "sphere.hpp"

bool RT_Parser::createSphereShape(std::map<ObjectGroup, size_t>& objectCounters, std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create sphere (old) shape");
	Sphere* p_sphere = new Sphere(objectCounters[SHAPES]);

	// Get coordinates
	if (!getVector3(p_sphere->basis.coord, line_s)) {
		delete p_sphere;
		return false;
	}

	// Get radius
	p_sphere->radius = getFloat(line_s);
	if (p_sphere->radius == NAN) {
		delete p_sphere;
		return false;
	}
	p_sphere->radius *= .5f;

	// get color
	if (!getColor(p_sphere->color, line_s)) {
		delete p_sphere;
		return false;
	}

	if (!line_s.eof()) {
		delete p_sphere;
		return false;
	}

	parser.world.shapes.push_back(p_sphere);
	Logger::log(DEBUG, "Create sphere (old) shape - OK");
	return true;
}

bool RT_Parser::createCylinderShape(std::map<ObjectGroup, size_t>& objectCounters, std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create cylinder (old) shape");
	(void)objectCounters;
	(void)line_s;
	(void)parser;
	return true;
}

bool RT_Parser::createSphereShapeNew(std::map<ObjectGroup, size_t>& objectCounters, std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create sphere shape");
	Sphere* p_sphere = new Sphere(objectCounters[SHAPES]);

	// Get coordinates
	if (!getVector3(p_sphere->basis.coord, line_s)) {
		delete p_sphere;
		return false;
	}

	// Get radius
	p_sphere->radius = getFloat(line_s);
	if (p_sphere->radius == NAN) {
		delete p_sphere;
		return false;
	}
	p_sphere->radius *= .5f;

	// get color
	if (!getColor(p_sphere->color, line_s)) {
		delete p_sphere;
		return false;
	}

	if (line_s.eof()) {
		parser.world.shapes.push_back(p_sphere);
		Logger::log(DEBUG, "Create sphere shape (miniRT) - OK");
		return true;
	}

	// Get basis
	if (!getUpBasis(p_sphere->basis, line_s)) {
		delete p_sphere;
		return false;
	}

	if (!line_s.eof()) {
		delete p_sphere;
		return false;
	}

	parser.world.shapes.push_back(p_sphere);
	Logger::log(DEBUG, "Create sphere shape (new) - OK");
	return true;
}

bool RT_Parser::createCylinderShapeNew(std::map<ObjectGroup, size_t>& objectCounters, std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create cylinder (new) shape");
	(void)objectCounters;
	(void)line_s;
	(void)parser;
	return true;
}

bool RT_Parser::createConeShape(std::map<ObjectGroup, size_t>& objectCounters, std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create cone shape");
	(void)objectCounters;
	(void)line_s;
	(void)parser;
	return true;
}

bool RT_Parser::createCubeShape(std::map<ObjectGroup, size_t>& objectCounters, std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create cube shape");
	(void)objectCounters;
	(void)line_s;
	(void)parser;
	return true;
}

bool RT_Parser::createPyramidShape(std::map<ObjectGroup, size_t>& objectCounters, std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create pyramid shape");
	(void)objectCounters;
	(void)line_s;
	(void)parser;
	return true;
}

bool RT_Parser::createHalfSphereShape(std::map<ObjectGroup, size_t>& objectCounters, std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create half-sphere shape");
	(void)objectCounters;
	(void)line_s;
	(void)parser;
	return true;
}

