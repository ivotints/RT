#include <cstdio>
#include <fstream>
#include <sstream>
#include "utils.hpp"
#include "rt_parser.hpp"
#include "rt_parser_utils.hpp"
#include "logger.hpp"
#include "camera.hpp"
#include "plane.hpp"
#include "GLSL/glsl.hpp"

// inline glsl::quaternion lookRotationXZ(glsl::vec3 forward)
// {
//     // 1. проекция на XZ и нормализация
//     forward.y = 0.0f;
//     float len2 = forward.x*forward.x + forward.z*forward.z;
//     if (len2 < EPS_GEOM)
//         return glsl::quaternion(); // identity

//     forward = forward * (1.0f / std::sqrt(len2));

//     // 2. yaw относительно -Z (OpenGL forward)
//     float yaw = std::atan2(forward.x, -forward.z);

//     // 3. поворот вокруг мирового Y
//     return glsl::fromAxisAngle(glsl::vec3(0,1,0), yaw);
// }

bool RT_Parser::createCamera(std::map<ObjectGroup, size_t>& objectCounters, std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create camera");
	Camera* camera = new Camera(objectCounters[CAMERAS]);

	// Get coordinates
	if (!getVector3(camera->basis.eye, line_s)) {
		delete camera;
		return false;
	}

	// Get forward vector
	glsl::vec3 forward1;
	if (!getVector3(forward1, line_s)) {
		delete camera;
		return false;
	}

	// glsl::vec3 forward0(0,0,-1);
	// forward1 = normalize(forward1);
	// glsl::vec3 axis = glsl::normalize(cross(forward0, forward1));
	// float dot = glsl::dot(forward0, forward1);
	// float angle = acos(dot);
	// axis = axis * sin(angle/2);
	// glsl::quaternion q (cos(angle/2), axis.x, axis.y, axis.z);
	// camera->setOrientation(q);
	// camera->updateBasis();

	glsl::vec3 forward = normalize(forward1);
	glsl::vec3 worldUp = glsl::vec3(0,1,0);

	// если почти параллельны
	if (abs(dot(forward, worldUp)) > 0.999f)
		worldUp = glsl::vec3(1,0,0);  // запасной up

	glsl::vec3 right = normalize(cross(worldUp, forward));
	glsl::vec3 up = cross(forward, right);


	glsl::mat3 m;
	m[0] = right;
	m[1] = up;
	m[2] = -forward;
	camera->setOrientation(fromMatrix(m));
	camera->updateBasis();

	// camera->setOrientation(lookRotationXZ(camera->basis.forward));
	// camera->basis.right   = glsl::normalize(glsl::cross(camera->basis.forward, glsl::vec3(0,1,0)));
	// camera->basis.up      = glsl::normalize(glsl::cross(camera->basis.right, camera->basis.forward));

	// camera->updateBasis();

	// camera->setPitch(asin(camera->basis.forward.y));
	// camera->setYaw(atan2(camera->basis.forward.x, camera->basis.forward.z));
	// camera->updateBasis();

	// camera->basis.right = glsl::normalize(glsl::cross(camera->basis.forward, glsl::vec3(0,1,0)));
	// camera->basis.up    = glsl::cross(camera->basis.right, camera->basis.forward);

	// Get angle
	float f = getFloat(line_s);
	if (f == NAN) {
		delete camera;
		return false;
	}
	f *= M_PIf / 180.f;
	camera->setFovY(f);

	if (!line_s.eof()) {
		delete camera;
		return false;
	}

	camera->setViewMatrix();

	parser.world.cameras.push_back(camera);
	Logger::log(DEBUG, "Create camera - OK");
	return true;
}

bool RT_Parser::createPlane(std::map<ObjectGroup, size_t>& objectCounters, std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create plane (old)");
	Plane* p_plane = new Plane(objectCounters[PLANES]);
	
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

bool RT_Parser::createPlaneNew(std::map<ObjectGroup, size_t>& objectCounters, std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create plane (new)");
	Plane* p_plane = new Plane(objectCounters[PLANES]);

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
