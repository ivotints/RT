#include "rt_parser.hpp"
#include "plane.hpp"
#include "sphere.hpp"
#include "cylinder.hpp"
#include "parallel_light.hpp"
#include "mesh.hpp"

bool createCamera(std::vector<std::string> line, World& world) {
	Logger::log(DEBUG, "Create camera");
	Camera* camera = new Camera(world.objectCounters[CAMERAS]);

	// C		coordinates	normal	angle
	// C		-14,5,0		-1,0,0	70

	// Check that it has 3 arguments + identifier
	if (line.size() != 4) {
		Logger::log(LogLevel::ERROR, "Camera: Wrong number of arguments");
		delete camera;
		return false;
	}

	// Get coordinates
	if (!get3Floats(line[1], camera->basis.eye)) {
		Logger::log(LogLevel::ERROR, "Camera: invalid coordinates");
		delete camera;
		return false;
	}

	// Get forward vector
	glsl::vec3 forward;
	if (!get3Floats(line[2], forward)) {
		Logger::log(LogLevel::ERROR, "Camera: invalid direction");
		delete camera;
		return false;
	}


	forward = normalize(forward);
	glsl::vec3 worldUp = glsl::vec3(0, 1, 0);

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

	// Get angle
	float fov;
	if (!getFloat(line[3], fov)) {
		Logger::log(LogLevel::ERROR, "Camera: invalid fov angle");
		delete camera;
		return false;
	}

	fov *= M_PIf / 180.f;
	camera->setFovY(fov);
	camera->setViewMatrix();

	world.cameras.push_back(camera);
	Logger::log(DEBUG, "Create camera - OK");
	return true;
}

bool createAmbianceLight(std::vector<std::string> line, World& world) {
	Logger::log(DEBUG, "Create ambiance light");
	AmbianceLight* light = new AmbianceLight(world.objectCounters[LIGHTS]);

	// A		ratio	color
    // A		0.2		255,155,55

	// Check that it has 2 arguments + identifier
    if (line.size() != 3) {
        Logger::log(LogLevel::ERROR, "AmbianceLight: Wrong number of arguments");
        delete light;
        return false;
    }

	if (!getFloat(line[1], light->ratio)) {
		Logger::log(LogLevel::ERROR, "AmbianceLight: invalid ratio");
		delete light;
		return false;
	}
	if (!get_Color(line[2], light->color.rgba)) {
		Logger::log(LogLevel::ERROR, "AmbianceLight: invalid color");
		delete light;
		return false;
	}

	world.lights.push_back(light);
	Logger::log(DEBUG, "Create ambiance light - OK");
	return true;
}

bool createDirectLight(std::vector<std::string> line, World& world) {
	Logger::log(DEBUG, "Create direct light");
	DirectLight* light = new DirectLight(world.objectCounters[LIGHTS]);

    // L		coordinates ratio	color
    // L		-10,7,0		0.3		255,255,255

	// Check that it has 3 arguments + identifier
    if (line.size() != 4) {
        Logger::log(LogLevel::ERROR, "DirectLight: Wrong number of arguments");
        delete light;
        return false;
    }

	// parse coordinate
	if (!get3Floats(line[1], light->basis.coord)) {
		Logger::log(LogLevel::ERROR, "DirectLight: invalid coordinates");
		delete light;
		return false;
	}

	// parse ratio
	if (!getFloat(line[2], light->ratio)) {
		Logger::log(LogLevel::ERROR, "DirectLight: invalid ratio");
		delete light;
		return false;
	}

	// parse color
	if (!get_Color(line[3], light->color.rgba)) {
		Logger::log(LogLevel::ERROR, "DirectLight: invalid color");
		delete light;
		return false;
	}

	world.lights.push_back(light);
	Logger::log(DEBUG, "Create direct light - OK");
	return true;
}

// --- new entity creators --------------------------------------------------

bool createPlane(std::vector<std::string> line, World& world) {
	Logger::log(DEBUG, "Create plane");
	Plane* plane = new Plane(world.objectCounters[PLANES]);

	// pl	point	normal	color
	// pl	0,10,0	0,0,0	128,0,0
	if (line.size() != 4) {
		Logger::log(LogLevel::ERROR, "Plane: Wrong number of arguments");
		delete plane;
		return false;
	}

	if (!get3Floats(line[1], plane->basis.coord)) {
		Logger::log(LogLevel::ERROR, "Plane: invalid point");
		delete plane;
		return false;
	}
	glsl::vec3 norm;
	if (!get3Floats(line[2], norm)) {
		Logger::log(LogLevel::ERROR, "Plane: invalid normal");
		delete plane;
		return false;
	}
	plane->basis.CreateFromUp(glsl::vec4(norm, 0.f));

	if (!get_Color(line[3], plane->color.rgba)) {
		Logger::log(LogLevel::ERROR, "Plane: invalid color");
		delete plane;
		return false;
	}

	world.planes.push_back(plane);
	Logger::log(DEBUG, "Create plane - OK");
	return true;
}

bool createSphereShape(std::vector<std::string> line, World& world) {
	Logger::log(DEBUG, "Create sphere shape");
	Sphere* sph = new Sphere(world.objectCounters[SHAPES]);

	// sp	coordinates	diameter	color
	// sp	-1,1,0		1.2			125,25,25
	if (line.size() != 4) {
		Logger::log(LogLevel::ERROR, "Sphere: Wrong number of arguments");
		delete sph;
		return false;
	}

	// Get coordinates
	if (!get3Floats(line[1], sph->basis.coord)) {
		Logger::log(LogLevel::ERROR, "Sphere: invalid coordinates");
		delete sph;
		return false;
	}

	// Get radius
	float diam;
	if (!getFloat(line[2], diam)) {
		Logger::log(LogLevel::ERROR, "Sphere: invalid diameter");
		delete sph;
		return false;
	}
	sph->radius = diam * 0.5f;

	// Get color
	if (!get_Color(line[3], sph->color.rgba)) {
		Logger::log(LogLevel::ERROR, "Sphere: invalid color");
		delete sph;
		return false;
	}

	world.shapes.push_back(sph);
	Logger::log(DEBUG, "Create sphere shape - OK");
	return true;
}

bool createCylinderShape(std::vector<std::string> line, World& world) {
	std::string shapename = "Cylinder";
	Logger::log(DEBUG, "Create " + shapename + " shape");
	Cylinder* shape = new Cylinder(world.objectCounters[SHAPES]);

	// cy	coordinates	normal	diameter	height	color
	// cy	10,0,5	0,0,0	2.8	20	140,140,140
	if (line.size() != 6) {
		Logger::log(LogLevel::ERROR, shapename + ": Wrong number of arguments");
		delete shape;
		return false;
	}

	// Get coordinates
	if (!get3Floats(line[1], shape->basis.coord)) {
		Logger::log(LogLevel::ERROR, shapename + ": invalid coordinates");
		delete shape;
		return false;
	}

	glsl::vec3 vec3_;
	// Get normal
	if (!get3Floats(line[2], vec3_)) {
		Logger::log(LogLevel::ERROR, shapename + ": invalid coordinates");
		delete shape;
		return false;
	}
	shape->basis.CreateFromUp(vec3_);

	// Get radius
	float float_;
	if (!getFloat(line[3], float_)) {
		Logger::log(LogLevel::ERROR, shapename + ": invalid diameter");
		delete shape;
		return false;
	}
	shape->radius = float_ * 0.5f;

	// Get height
	if (!getFloat(line[4], float_)) {
		Logger::log(LogLevel::ERROR, shapename + ": invalid diameter");
		delete shape;
		return false;
	}
	shape->height = float_;

	// Get color
	if (!get_Color(line[5], shape->color.rgba)) {
		Logger::log(LogLevel::ERROR, shapename + ": invalid color");
		delete shape;
		return false;
	}

	world.shapes.push_back(shape);
	Logger::log(DEBUG, "Create " +shapename + " shape - OK");
	return true;
}

bool createParallelLight(std::vector<std::string> line, World& world) {
    Logger::log(DEBUG, "Create parallel light");
    ParallelLight* light = new ParallelLight(world.objectCounters[LIGHTS]);

    // PL    coordinates    normal    ratio    color
    if (line.size() != 5) {
        Logger::log(LogLevel::ERROR, "ParallelLight: Wrong number of arguments");
        delete light;
        return false;
    }
    if (!get3Floats(line[1], light->basis.coord)) {
        Logger::log(LogLevel::ERROR, "ParallelLight: invalid coordinates");
        delete light;
        return false;
    }
    glsl::vec3 norm;
    if (!get3Floats(line[2], norm)) {
        Logger::log(LogLevel::ERROR, "ParallelLight: invalid normal");
        delete light;
        return false;
    }
    light->basis.CreateFromUp(glsl::vec4(norm, 0.f));

    if (!getFloat(line[3], light->ratio)) {
        Logger::log(LogLevel::ERROR, "ParallelLight: invalid ratio");
        delete light;
        return false;
    }
    if (!get_Color(line[4], light->color.rgba)) {
        Logger::log(LogLevel::ERROR, "ParallelLight: invalid color");
        delete light;
        return false;
    }

    world.lights.push_back(light);
    Logger::log(DEBUG, "Create parallel light - OK");
    return true;
}

// obj coord norm size path
bool createObjMesh(std::vector<std::string> line, World& world) {
    Logger::log(DEBUG, "Create obj mesh");
    Mesh* mesh = new Mesh(world.objectCounters[SHAPES]);
    
    // Check that it has 4 arguments + identifier
    if (line.size() != 5) {
        Logger::log(LogLevel::ERROR, "Obj Mesh: Wrong number of arguments");
        delete mesh;
        return false;
    }

    if (!get3Floats(line[1], mesh->basis.coord)) {
        Logger::log(LogLevel::ERROR, "Obj Mesh: invalid coordinates");
        delete mesh;
        return false;
    }

    glsl::vec3 norm;
    if (!get3Floats(line[2], norm)) {
        Logger::log(LogLevel::ERROR, "Obj Mesh: invalid normal");
        delete mesh;
        return false;
    }
    
    float size;
    if (!getFloat(line[3], size)) {
        Logger::log(LogLevel::ERROR, "Obj Mesh: invalid size");
        delete mesh;
        return false;
    }

    mesh->filepath = line[4];
    
    if (!mesh->loadObj()) {
        delete mesh;
        return false;
    }

    mesh->basis.CreateFromUp(glsl::vec4(norm, 0.f));
    mesh->basis.i = mesh->basis.i * size;
    mesh->basis.j = mesh->basis.j * size;
    mesh->basis.k = mesh->basis.k * size;

    mesh->transform();

    world.shapes.push_back(mesh);
    Logger::log(DEBUG, "Create obj mesh - OK");
    return true;
}
