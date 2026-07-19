#include "rt_parser.hpp"

#include <array>
#include <cctype>
#include <sstream>
#include <unordered_map>

#include "mesh.hpp"
#include "parallel_light.hpp"
#include "plane.hpp"
#include "primitive_shape.hpp"

namespace {

std::string toLowerCopy(std::string value)
{
	for (char& c : value)
		c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
	return value;
}

bool parseFloatList(const std::string& token, std::vector<float>& out)
{
	out.clear();
	std::stringstream ss(token);
	std::string part;

	while (std::getline(ss, part, ','))
	{
		if (part.empty())
			return false;

		float value = 0.f;
		if (!getFloat(part, value))
			return false;

		out.push_back(value);
	}

	return !out.empty();
}

bool parseDirectionToken(const std::string& token, glsl::vec3& out)
{
	if (token == "-")
	{
		out = glsl::vec3(0.f, 1.f, 0.f);
		return true;
	}

	if (!get3Floats(token, out))
		return false;

	if (glsl::length(out) < EPS_GEOM)
		return false;

	out = glsl::normalize(out);
	return true;
}

bool parseScaleToken(const std::string& token, glsl::vec3& out)
{
	if (token == "-")
	{
		out = glsl::vec3(1.f, 1.f, 1.f);
		return true;
	}

	std::vector<float> values;
	if (!parseFloatList(token, values))
		return false;

	if (values.size() == 1)
		out = glsl::vec3(values[0], values[0], values[0]);
	else if (values.size() == 2)
		out = glsl::vec3(values[0], values[1], values[0]);
	else if (values.size() == 3)
		out = glsl::vec3(values[0], values[1], values[2]);
	else
		return false;

	return out.x > EPS_GEOM && out.y > EPS_GEOM && out.z > EPS_GEOM;
}

bool resolveObjectType(const std::string& token, ObjectType& out)
{
	static const std::unordered_map<std::string, ObjectType> kTypeMap = {
		{"plane", PLANE},
		{"pl", PLANE},
		{"sphere", SPHERE},
		{"sp", SPHERE},
		{"cylinder", CYLINDER},
		{"cy", CYLINDER},
		{"cone", CONE},
		{"co", CONE},
		{"cube", CUBE},
		{"cu", CUBE},
		{"pyramid", PYRAMID},
		{"py", PYRAMID},
		{"icosphere", ICOSPHERE},
		{"is", ICOSPHERE},
		{"cone_trunc", CONE_TRUNC},
		{"ct", CONE_TRUNC},
		{"pyramid_trunc", PYRAMID_TRUNC},
		{"pt", PYRAMID_TRUNC},
		{"torus", TORUS},
		{"to", TORUS},
		{"sphere_alt", SPHERE_ALT},
		{"sa", SPHERE_ALT},
		{"sl", SQUARE_LIGHT},
		{"cl", CIRCLE_LIGHT},
	};

	const std::string key = toLowerCopy(token);
	const auto it = kTypeMap.find(key);
	if (it == kTypeMap.end())
		return false;

	out = it->second;
	return true;
}

bool applyMaterialOrColor(Shape& shape, const std::string& token, World& world)
{
	if (token == "-")
	{
		shape.color = Color(255, 255, 255, 255);
		// shape.material_name.clear();
		// shape.material = nullptr;
		return true;
	}

	_Color rgb;
	if (get_Color(token, rgb))
	{
		shape.color.rgba = rgb;
		// shape.material_name.clear();
		// shape.material = nullptr;
		return true;
	}

	const std::string materialName = toLowerCopy(token);
	const auto it = world.materialName2Idx.find(materialName);
	if (it == world.materialName2Idx.end())
	{
		Logger::log(LogLevel::ERROR, "Object: unknown material", token);
		return false;
	}
	shape.materialIndices.assign(shape.mesh.size(), it->second);
	return true;
}

} // namespace

void ensureMaterialPlaceholders(World& world)
{
	if (world.materialName2Idx.find("glass") == world.materialName2Idx.end())
	{
		Material* glass = new Material();
		glass->albedo = Colorf(0.98f, 0.99f, 1.0f, 1.0f);
		glass->emissive = Colorf(0.0f, 0.0f, 0.0f, 1.0f);
		glass->metalness = 0.0f;
		glass->roughness = 0.0f;
		glass->opacity = 0.05f;
		glass->ao = 1.0f;
		glass->ior = 1.5f;
		glass->height = 0.0f;
		
		world.materialName2Idx["glass"] = world.materials.size();
		world.materials.push_back(glass);
	}

	if (world.materialName2Idx.find("mirror") == world.materialName2Idx.end())
	{
		Material* mirror = new Material();
		mirror->albedo = Colorf(0.95f, 0.95f, 0.95f, 1.0f);
		mirror->emissive = Colorf(0.0f, 0.0f, 0.0f, 1.0f);
		mirror->metalness = 0.99f;
		mirror->roughness = 0.0f;
		mirror->opacity = 1.0f;
		mirror->ao = 1.0f;
		mirror->ior = 1.0f;
		mirror->height = 0.0f;
		
		world.materialName2Idx["mirror"] = world.materials.size();
		world.materials.push_back(mirror);
	}

	if (world.materialName2Idx.find("gold") == world.materialName2Idx.end())
	{
		Material* gold = new Material();
		gold->albedo = Colorf(1.0f, 0.766f, 0.336f, 1.0f);
		gold->emissive = Colorf(0.0f, 0.0f, 0.0f, 1.0f);
		gold->metalness = 1.0f;
		gold->roughness = 0.2f;
		gold->opacity = 1.0f;
		gold->ao = 1.0f;
		gold->ior = 1.0f;
		gold->height = 0.0f;

		world.materialName2Idx["gold"] = world.materials.size();
		world.materials.push_back(gold);
	}

	if (world.materialName2Idx.find("silver") == world.materialName2Idx.end())
	{
		Material* silver = new Material();
		silver->albedo = Colorf(0.972f, 0.960f, 0.915f, 1.0f);
		silver->emissive = Colorf(0.0f, 0.0f, 0.0f, 1.0f);
		silver->metalness = 1.0f;
		silver->roughness = 0.12f;
		silver->opacity = 1.0f;
		silver->ao = 1.0f;
		silver->ior = 1.0f;
		silver->height = 0.0f;

		world.materialName2Idx["silver"] = world.materials.size();
		world.materials.push_back(silver);
	}
}

bool createCamera(const Args& line, World& world)
{
	Logger::log(DEBUG, "Create camera");
	Camera* camera = new Camera(world.objectCounters[CAMERAS]);

	if (line.size() != 4)
	{
		Logger::log(LogLevel::ERROR, "Camera: wrong number of arguments");
		delete camera;
		return false;
	}

	if (!get3Floats(line[1], camera->basis.eye))
	{
		Logger::log(LogLevel::ERROR, "Camera: invalid coordinates");
		delete camera;
		return false;
	}

	glsl::vec3 forward;
	if (!get3Floats(line[2], forward) || glsl::length(forward) < EPS_GEOM)
	{
		Logger::log(LogLevel::ERROR, "Camera: invalid direction");
		delete camera;
		return false;
	}

	forward = glsl::normalize(forward);
	glsl::vec3 worldUp(0.f, 1.f, 0.f);
	if (std::abs(dot(forward, worldUp)) > 0.999f)
		worldUp = glsl::vec3(1.f, 0.f, 0.f);

	const glsl::vec3 right = normalize(cross(worldUp, forward));
	const glsl::vec3 up = cross(forward, right);

	glsl::mat3 m;
	m[0] = right;
	m[1] = up;
	m[2] = -forward;
	camera->setOrientation(fromMatrix(m));
	camera->updateBasis();

	float fov = 0.f;
	if (!getFloat(line[3], fov))
	{
		Logger::log(LogLevel::ERROR, "Camera: invalid fov angle");
		delete camera;
		return false;
	}

	camera->setFovY(fov * M_PIf / 180.f);
	camera->setViewMatrix();

	world.cameras.push_back(camera);
	Logger::log(DEBUG, "Create camera - OK");
	return true;
}

bool createAmbianceLight(const Args& line, World& world)
{
	Logger::log(DEBUG, "Create ambiance light");
	AmbianceLight* light = new AmbianceLight(world.objectCounters[LIGHTS]);

	if (line.size() != 3)
	{
		Logger::log(LogLevel::ERROR, "AmbianceLight: wrong number of arguments");
		delete light;
		return false;
	}

	if (!getFloat(line[1], light->ratio))
	{
		Logger::log(LogLevel::ERROR, "AmbianceLight: invalid ratio");
		delete light;
		return false;
	}

	if (!get_Color(line[2], light->color.rgba))
	{
		Logger::log(LogLevel::ERROR, "AmbianceLight: invalid color");
		delete light;
		return false;
	}

	world.lights.push_back(light);
	Logger::log(DEBUG, "Create ambiance light - OK");
	return true;
}

bool createDirectLight(const Args& line, World& world)
{
	Logger::log(DEBUG, "Create direct light");
	DirectLight* light = new DirectLight(world.objectCounters[LIGHTS]);

	if (line.size() != 4)
	{
		Logger::log(LogLevel::ERROR, "DirectLight: wrong number of arguments");
		delete light;
		return false;
	}

	if (!get3Floats(line[1], light->basis.coord))
	{
		Logger::log(LogLevel::ERROR, "DirectLight: invalid coordinates");
		delete light;
		return false;
	}

	if (!getFloat(line[2], light->ratio))
	{
		Logger::log(LogLevel::ERROR, "DirectLight: invalid ratio");
		delete light;
		return false;
	}

	if (!get_Color(line[3], light->color.rgba))
	{
		Logger::log(LogLevel::ERROR, "DirectLight: invalid color");
		delete light;
		return false;
	}

	world.lights.push_back(light);
	Logger::log(DEBUG, "Create direct light - OK");
	return true;
}

bool createObject(const Args& line, World& world)
{
	ObjectType objectType;
	if (!resolveObjectType(line[0], objectType))
	{
		Logger::log(LogLevel::ERROR, "Object: unknown type", line[0]);
		return false;
	}

	if (line.size() != 5)
	{
		Logger::log(LogLevel::ERROR, "Object: wrong number of arguments", line[0]);
		return false;
	}

	glsl::vec3 position;
	if (!get3Floats(line[1], position))
	{
		Logger::log(LogLevel::ERROR, "Object: invalid position", line[1]);
		return false;
	}

	glsl::vec3 direction;
	if (!parseDirectionToken(line[2], direction))
	{
		Logger::log(LogLevel::ERROR, "Object: invalid direction", line[2]);
		return false;
	}

	glsl::vec3 scale;
	if (!parseScaleToken(line[3], scale))
	{
		Logger::log(LogLevel::ERROR, "Object: invalid scale", line[3]);
		return false;
	}

	if (objectType == PLANE)
	{
		Plane* plane = new Plane(world.objectCounters[PLANES]);
		plane->basis.coord = position;
		plane->basis.CreateFromUp(glsl::vec4(direction, 0.f));
		plane->halfSize = glsl::vec2(50.f * scale.x, 50.f * scale.z);

		if (!applyMaterialOrColor(*plane, line[4], world))
		{
			delete plane;
			return false;
		}

		world.shapes.push_back(plane);
		Logger::log(DEBUG, "Create plane - OK");
		return true;
	}

	PrimitiveShape* shape = new PrimitiveShape(world.objectCounters[SHAPES], objectType);
	glsl::vec3 objectPosition = position;
	glsl::vec3 objectScale = scale;

	// if (objectType == CYLINDER)
	// {
	// 	// Cylinder source mesh uses a doubled local height range.
	// 	// Interpret parsed height as full height value.
	// 	const float fullHeight = objectScale.z;
	// 	objectScale.z = fullHeight * 0.5f;
	// 	objectPosition += direction * (objectScale.z * 0.5f);
	// }

	shape->basis.coord = objectPosition;
	shape->basis.CreateFromUp(glsl::vec4(direction, 0.f));
	shape->scale = objectScale;

	if (!applyMaterialOrColor(*shape, line[4], world))
	{
		delete shape;
		return false;
	}

	world.shapes.push_back(shape);
	Logger::log(DEBUG, "Create object - OK", line[0]);
	return true;
}

bool createParallelLight(const Args& line, World& world)
{
	Logger::log(DEBUG, "Create parallel light");
	ParallelLight* light = new ParallelLight(world.objectCounters[LIGHTS]);

	if (line.size() != 5)
	{
		Logger::log(LogLevel::ERROR, "ParallelLight: wrong number of arguments");
		delete light;
		return false;
	}

	if (!get3Floats(line[1], light->basis.coord))
	{
		Logger::log(LogLevel::ERROR, "ParallelLight: invalid coordinates");
		delete light;
		return false;
	}

	glsl::vec3 norm;
	if (!get3Floats(line[2], norm) || glsl::length(norm) < EPS_GEOM)
	{
		Logger::log(LogLevel::ERROR, "ParallelLight: invalid normal");
		delete light;
		return false;
	}
	light->basis.CreateFromUp(glsl::vec4(glsl::normalize(norm), 0.f));

	if (!getFloat(line[3], light->ratio))
	{
		Logger::log(LogLevel::ERROR, "ParallelLight: invalid ratio");
		delete light;
		return false;
	}

	if (!get_Color(line[4], light->color.rgba))
	{
		Logger::log(LogLevel::ERROR, "ParallelLight: invalid color");
		delete light;
		return false;
	}

	world.lights.push_back(light);
	Logger::log(DEBUG, "Create parallel light - OK");
	return true;
}

bool createObjMesh(const Args& line, World& world)
{
	Logger::log(DEBUG, "Create obj mesh");
	Mesh* mesh = new Mesh(world.objectCounters[SHAPES]);

	// obj coord norm size path
	if (line.size() != 5)
	{
		Logger::log(LogLevel::ERROR, "Obj Mesh: wrong number of arguments");
		delete mesh;
		return false;
	}

	if (!get3Floats(line[1], mesh->basis.coord))
	{
		Logger::log(LogLevel::ERROR, "Obj Mesh: invalid coordinates");
		delete mesh;
		return false;
	}

	glsl::vec3 norm;
	if (!get3Floats(line[2], norm) || glsl::length(norm) < EPS_GEOM)
	{
		Logger::log(LogLevel::ERROR, "Obj Mesh: invalid normal");
		delete mesh;
		return false;
	}

	float size = 0.f;
	if (!getFloat(line[3], size) || size <= EPS_GEOM)
	{
		Logger::log(LogLevel::ERROR, "Obj Mesh: invalid size");
		delete mesh;
		return false;
	}

	mesh->fileOBJ = line[4];
	if (!mesh->loadOBJ(&world.materials, &world.materialName2Idx))
	{
		delete mesh;
		return false;
	}

	mesh->basis.CreateFromUp(glsl::vec4(glsl::normalize(norm), 0.f));
	mesh->basis.i = mesh->basis.i * size;
	mesh->basis.j = mesh->basis.j * size;
	mesh->basis.k = mesh->basis.k * size;
	mesh->transform();

	world.shapes.push_back(mesh);
	Logger::log(DEBUG, "Create obj mesh - OK");
	return true;
}
