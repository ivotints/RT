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
	Camera* camera = new Camera();

	// Get coordinates
	if (!getVector3(camera->basis.coord, line_s)) {
		delete camera;
		return false;
	}

	// Get forward vector
	if (!getVector3(camera->forward, line_s)) {
		delete camera;
		return false;
	}

	// Set basis
	// camera->basis.CreateFromForward(glsl::vec3(0,0,-1));
	camera->basis.coord = glsl::vec3(0,0,0);
	camera->basis.i = glsl::vec3(1,0,0);
	camera->basis.j = glsl::vec3(0,1,0);
	camera->basis.k = glsl::vec3(0,0,-1);
	glsl::quaternion quat = glsl::rotateFromTo(camera->basis.k, camera->forward, camera->basis.j);
	camera->Rotate(quat);

	// Get angle
	camera->setFovY(getFlat(line_s));
	if (camera->getFovY() == NAN) {
		delete camera;
		return false;
	}
	
	if (!line_s.eof()) {
		delete camera;
		return false;
	}

	camera->setViewMatrix();

	parser.world.cameras.push_back(camera);
	Logger::log(DEBUG, "Create camera - OK");
	return true;
}

bool RT_Parser::createPlane(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create plane (old)");
	Plane* p_plane = new Plane();
	
	// Get coordinates
	if (!getVector3(p_plane->basis.coord, line_s)) {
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

	parser.world.planes.push_back(p_plane);
	Logger::log(DEBUG, "Create plane (old) - OK");
	return true;
}

bool RT_Parser::createPlaneNew(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create plane (new)");
	Plane* p_plane = new Plane();

	// Get coordinates
	if (!getVector3(p_plane->basis.coord, line_s)) {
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

	parser.world.planes.push_back(p_plane);
	Logger::log(DEBUG, "Create plane (new) - OK");
	return true;
}
