#include <cstdio>
#include <fstream>
#include <sstream>
#include "utils.hpp"
#include "rt_parser.hpp"
#include "rt_parser_utils.hpp"
#include "logger.hpp"
#include "camera.hpp"
#include "plane.hpp"

bool RT_Parser::createCamera(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create camera");
	Camera* p_camera = new Camera();

	// Get coordinates
	if (!getVector4_Point(p_camera->basis.coord, line_s)) {
		delete p_camera;
		return false;
	}

	// Get forward vector
	if (!getVector4_Direction(p_camera->forward, line_s)) {
		delete p_camera;
		return false;
	}

	// Set basis
	p_camera->basis.CreateFromForward(p_camera->forward);

	// Get angle
	p_camera->angle = getFlat(line_s);
	if (p_camera->angle == NAN) {
		delete p_camera;
		return false;
	}
	
	if (!line_s.eof()) {
		delete p_camera;
		return false;
	}

	parser.world.cameras.push_back(p_camera);
	Logger::log(DEBUG, "Create camera - OK");
	return true;
}

bool RT_Parser::createPlane(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create plane (old)");
	Plane* p_plane = new Plane();
	
	// Get coordinates
	if (!getVector4_Point(p_plane->basis.coord, line_s)) {
		delete p_plane;
		return false;
	}

	// Get basis
	if (!getUpBasis(p_plane->basis, line_s)) {
		delete p_plane;
		return false;
	}

	if (!line_s.eof()) {
		delete p_plane;
		return false;
	}

	parser.world.shapes.push_back(p_plane);
	Logger::log(DEBUG, "Create plane (old) - OK");
	return true;
}

bool RT_Parser::createPlaneNew(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create plane (new)");
	Plane* p_plane = new Plane();

	// Get coordinates
	if (!getVector4_Point(p_plane->basis.coord, line_s)) {
		delete p_plane;
		return false;
	}

	// Get basis
	if (!getUpBasis(p_plane->basis, line_s)) {
		delete p_plane;
		return false;
	}

	// Get material
	if (!getMaterial(p_plane->material_name, line_s)) {
		delete p_plane;
		return false;
	}

	if (!line_s.eof()) {
		delete p_plane;
		return false;
	}

	parser.world.shapes.push_back(p_plane);
	Logger::log(DEBUG, "Create plane (new) - OK");
	return true;
}
