#include "rt_parser.hpp"

#include <array>
#include <cctype>
#include <cmath>
#include <sstream>
#include <unordered_map>

#include "mesh.hpp"
#include "plane.hpp"
#include "primitive_shape.hpp"

// namespace {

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
		{"l", DIRECT},
		{"s", PARALLEL},
		{"plane", PLANE},
		{"pl", PLANE},
		{"spplane", SPHERE_PLANE},
		{"sppl", SPHERE_PLANE},
		{"cyplane", CYLINDER_PLANE},
		{"cypl", CYLINDER_PLANE},
		{"coneplane", CONE_PLANE},
		{"copl", CONE_PLANE},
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
		{"square_light", SQUARE_LIGHT},
		{"sl", SQUARE_LIGHT},
		{"circle_light", CIRCLE_LIGHT},
		{"cl", CIRCLE_LIGHT},
		{"sphere_light", SPHERE_LIGHT},
		{"spl", SPHERE_LIGHT},
	};

	const std::string key = toLowerCopy(token);
	const auto it = kTypeMap.find(key);
	if (it == kTypeMap.end())
		return false;

	out = it->second;
	return true;
}

bool applyMaterial(Object& object, const std::string& token, World& world)
{
	Color color = Color(255, 255, 255, 255);
	bool new_material  = false;

	if (token == "-")
		new_material = true;

	_Color rgb;
	if (get_Color(token, rgb))
	{
		color.rgba = rgb;
		new_material = true;
	}

	size_t idx;
	if (new_material) {
		Material* material = new Material();
		material->albedo = Colorf(Color::Color2Colorf(color));
		
		idx = world.materials.size();
		std::string materialName = std::to_string(object.type).append("_").append(std::to_string(idx));
		world.materialName2Idx[materialName] = idx;
		world.materials.push_back(material);
	} else {
		const std::string materialName = toLowerCopy(token);
		const auto it = world.materialName2Idx.find(materialName);
		if (it == world.materialName2Idx.end())
		{
			Logger::log(LogLevel::ERROR, "Object: unknown material", token);
			return false;
		}
		idx = it->second;
	}
	object.materialIdx = idx;
	// shape.materialIndices.assign(shape.mesh.size(), idx);
	return true;
}

// } // namespace

// void ensureMaterialPlaceholders(World& world)
// {
// 	if (world.materialName2Idx.find("glass") == world.materialName2Idx.end())
// 	{
// 		Material* glass = new Material();
// 		glass->albedo = Colorf(0.98f, 0.99f, 1.0f, 1.0f);
// 		glass->emissive = Colorf(0.0f, 0.0f, 0.0f, 1.0f);
// 		glass->metalness = 0.0f;
// 		glass->roughness = 0.0f;
// 		glass->opacity = 0.05f;
// 		glass->ao = 1.0f;
// 		glass->ior = 1.5f;
// 		glass->height = 0.0f;
		
// 		world.materialName2Idx["glass"] = world.materials.size();
// 		world.materials.push_back(glass);
// 	}

// 	if (world.materialName2Idx.find("mirror") == world.materialName2Idx.end())
// 	{
// 		Material* mirror = new Material();
// 		mirror->albedo = Colorf(0.95f, 0.95f, 0.95f, 1.0f);
// 		mirror->emissive = Colorf(0.0f, 0.0f, 0.0f, 1.0f);
// 		mirror->metalness = 0.99f;
// 		mirror->roughness = 0.0f;
// 		mirror->opacity = 1.0f;
// 		mirror->ao = 1.0f;
// 		mirror->ior = 1.0f;
// 		mirror->height = 0.0f;
		
// 		world.materialName2Idx["mirror"] = world.materials.size();
// 		world.materials.push_back(mirror);
// 	}

// 	if (world.materialName2Idx.find("gold") == world.materialName2Idx.end())
// 	{
// 		Material* gold = new Material();
// 		gold->albedo = Colorf(1.0f, 0.766f, 0.336f, 1.0f);
// 		gold->emissive = Colorf(0.0f, 0.0f, 0.0f, 1.0f);
// 		gold->metalness = 1.0f;
// 		gold->roughness = 0.2f;
// 		gold->opacity = 1.0f;
// 		gold->ao = 1.0f;
// 		gold->ior = 1.0f;
// 		gold->height = 0.0f;

// 		world.materialName2Idx["gold"] = world.materials.size();
// 		world.materials.push_back(gold);
// 	}

// 	if (world.materialName2Idx.find("silver") == world.materialName2Idx.end())
// 	{
// 		Material* silver = new Material();
// 		silver->albedo = Colorf(0.972f, 0.960f, 0.915f, 1.0f);
// 		silver->emissive = Colorf(0.0f, 0.0f, 0.0f, 1.0f);
// 		silver->metalness = 1.0f;
// 		silver->roughness = 0.12f;
// 		silver->opacity = 1.0f;
// 		silver->ao = 1.0f;
// 		silver->ior = 1.0f;
// 		silver->height = 0.0f;

// 		world.materialName2Idx["silver"] = world.materials.size();
// 		world.materials.push_back(silver);
// 	}
// }

bool setRT(const Args& line, World& world)
{
	Logger::log(DEBUG, "set samples");

	if (line.size() != 5)
	{
		Logger::log(LogLevel::ERROR, "RT: wrong number of arguments");
		return false;
	}

	// Threads
	int threads = 1;
	if (!getInt(line[1], threads))
	{
		Logger::log(LogLevel::ERROR, "RT: invalid threads");
		return false;
	}
	world.threads_N = std::clamp(threads, 8, 64);

	// Samples
	int samples = 1;
	if (!getInt(line[2], samples))
	{
		Logger::log(LogLevel::ERROR, "RT: invalid samples");
		return false;
	}
	world.samples = std::clamp(samples, 8, 4096);

	// Max depth
	int max_depth = 1;
	if (!getInt(line[3], max_depth))
	{
		Logger::log(LogLevel::ERROR, "RT: invalid max depth");
		return false;
	}
	

	// Russian roulette
	int rr = 1;
	if (!getInt(line[4], rr))
	{
		Logger::log(LogLevel::ERROR, "RT: invalid Russian roulette");
		return false;
	}
	world.rr = std::clamp(rr, 3, 16);

	Logger::log(DEBUG, "Set RT - OK");
	return true;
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
	float forward_up = dot(forward, worldUp);
	if ( forward_up > 0.999f)
		worldUp = glsl::vec3(0.f, 0.f, -1.f);
	else if ( forward_up < -0.999f)
		worldUp = glsl::vec3(0.f, 0.f, 1.f);

	const glsl::vec3 right = normalize(cross(worldUp, forward));
	const glsl::vec3 up = cross(forward, right);
	// std::cout << "camera: " << camera->id << std::endl;
	// std::cout << "right: " << right << std::endl;
	// std::cout << "up: " << up << std::endl;
	// std::cout << "forward: " << forward << std::endl;

	glsl::mat3 m;
	m[0] = right;
	m[1] = up;
	m[2] = forward;
	camera->setOrientation(fromMatrix(m));
	camera->basis.right = right;
	camera->basis.up = up;
	camera->basis.forward = forward;
	// camera->updateBasis();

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
	// AmbianceLight* light = new AmbianceLight(world.objectCounters[LIGHTS]);

	if (line.size() != 3)
	{
		Logger::log(LogLevel::ERROR, "AmbianceLight: wrong number of arguments");
		// delete light;
		return false;
	}

	if (!getFloat(line[1], world.ambientStrength))
	{
		Logger::log(LogLevel::ERROR, "AmbianceLight: invalid ratio");
		// delete light;
		return false;
	}

	Color tmpColor = Color();
	if (!get_Color(line[2], tmpColor.rgba))
	{
		Logger::log(LogLevel::ERROR, "AmbianceLight: invalid color");
		// delete light;
		return false;
	}

	world.ambientColor = Color::Color2Colorf(tmpColor);
	// world.lights.push_back(light);
	Logger::log(DEBUG, "Create ambiance light - OK");
	return true;
}

bool createDirectLight(const Args& line, World& world)
{
	Logger::log(DEBUG, "Create direct light");
	Light* light = new Light(world.objectCounters[LIGHTS]);

	if (!resolveObjectType(line[0], light->type))
	{
		Logger::log(LogLevel::ERROR, "Object: unknown type", line[0]);
		return false;
	}

	if (line.size() != 6)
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

	if (!getFloat(line[2], light->radius) || light->radius < EPS_GEOM)
	{
		Logger::log(LogLevel::ERROR, "DirectLight: invalid radius");
		delete light;
		return false;
	}

	if (!getFloat(line[3], light->ratio) || light->ratio < EPS_GEOM)
	{
		Logger::log(LogLevel::ERROR, "DirectLight: invalid ratio");
		delete light;
		return false;
	}

	if (!getFloat(line[4], light->influenceRadius) || light->influenceRadius < EPS_GEOM)
	{
		Logger::log(LogLevel::ERROR, "DirectLight: invalid influence radius");
		delete light;
		return false;
	}

	if (!get_Color(line[5], light->color.rgba))
	{
		Logger::log(LogLevel::ERROR, "DirectLight: invalid color");
		delete light;
		return false;
	}

	world.lights.push_back(light);
	Logger::log(DEBUG, "Create direct light - OK");

	Material* lightMaterial = new Material();
	lightMaterial->materialType = EMISSIVE;
	lightMaterial->albedo = Color::Color2Colorf(light->color);
	const float maxColorChannel = std::max({
		lightMaterial->albedo.r,
		lightMaterial->albedo.g,
		lightMaterial->albedo.b
	});
	if (maxColorChannel > 0.0f)
		lightMaterial->albedo /= maxColorChannel;
	lightMaterial->visibleEmission = lightMaterial->albedo;
	lightMaterial->lightingEmission = lightMaterial->albedo;
	lightMaterial->emissionIntensity =
		1.0f - std::exp(-light->ratio / 1000.0f);

	const std::string materialName =
		"direct_light_" + std::to_string(world.materials.size());
	world.materialName2Idx[materialName] = world.materials.size();
	world.materials.push_back(lightMaterial);

	Args args;
	args.push_back("spl");
	args.push_back(line[1]);
	args.push_back(line[2]);
	args.push_back(materialName);

	Logger::log(DEBUG, "Create sphere plane for direct light", line[0]);
	return createSpherePlane(args, world);
	// return true;
}

bool createParallelLight(const Args& line, World& world)
{
	Logger::log(DEBUG, "Create parallel light");
	Light* light = new Light(world.objectCounters[LIGHTS]);

	if (!resolveObjectType(line[0], light->type))
	{
		Logger::log(LogLevel::ERROR, "Object: unknown type", line[0]);
		return false;
	}

	if (line.size() != 4)
	{
		Logger::log(LogLevel::ERROR, "ParallelLight: wrong number of arguments");
		delete light;
		return false;
	}

	glsl::vec3 v3;

	if (!get3Floats(line[1], v3))
	{
		Logger::log(LogLevel::ERROR, "ParallelLight: invalid coordinates");
		delete light;
		return false;
	}

	light->basis.forward = glsl::normalize(v3);

	if (!getFloat(line[2], light->ratio) || light->ratio < EPS_GEOM)
	{
		Logger::log(LogLevel::ERROR, "ParallelLight: invalid ratio");
		delete light;
		return false;
	}

	// if (!getFloat(line[3], light->influenceRadius))
	// {
	// 	Logger::log(LogLevel::ERROR, "ParallelLight: invalid ratio");
	// 	delete light;
	// 	return false;
	// }

	if (!get_Color(line[3], light->color.rgba))
	{
		Logger::log(LogLevel::ERROR, "ParallelLight: invalid color");
		delete light;
		return false;
	}

	world.lights.push_back(light);
	Logger::log(DEBUG, "Create parallel light - OK");
	return true;
}

namespace EmissionSamples
{
    inline constexpr float HALF_SIZE = 0.5f;
    inline constexpr float SAMPLE_MARGIN = 0.001f;
    
	inline constexpr int SQUARE_POINTS = 32;
    inline const std::vector<glsl::vec4> SQUARE = []()
	{
		std::vector<glsl::vec4> points;
		points.reserve(SQUARE_POINTS);

		constexpr float step =
			1 / static_cast<float>(SQUARE_POINTS);

		for (int i = 0; i < SQUARE_POINTS; ++i)
		{
			points.emplace_back(
				-HALF_SIZE - SAMPLE_MARGIN + step * i,
				-HALF_SIZE - SAMPLE_MARGIN,
				0.0f,
				1.0f
			);
		}
		for (int i = 0; i < SQUARE_POINTS; ++i)
		{
			points.emplace_back(
				-HALF_SIZE - SAMPLE_MARGIN + step * i,
				HALF_SIZE - SAMPLE_MARGIN,
				0.0f,
				1.0f
			);
		}
		for (int i = 0; i < SQUARE_POINTS; ++i)
		{
			points.emplace_back(
				-HALF_SIZE - SAMPLE_MARGIN,
				-HALF_SIZE - SAMPLE_MARGIN + step * i,
				0.0f,
				1.0f
			);
		}
		for (int i = 0; i < SQUARE_POINTS; ++i)
		{
			points.emplace_back(
				HALF_SIZE - SAMPLE_MARGIN,
				-HALF_SIZE - SAMPLE_MARGIN + step * i,
				0.0f,
				1.0f
			);
		}

        return points;
	}();

	inline constexpr float R = .5f - SAMPLE_MARGIN;
	inline constexpr int CIRCLE_POINTS = 128;
	inline const std::vector<glsl::vec4> CIRCLE = []()
	{
		std::vector<glsl::vec4> points;
		points.reserve(CIRCLE_POINTS);

		constexpr float PI =
			3.14159265358979323846f;

		constexpr float step =
			2.0f * PI / static_cast<float>(CIRCLE_POINTS);

		for (int i = 0; i < CIRCLE_POINTS; ++i)
		{
			float angle =
				static_cast<float>(i) * step;

			points.emplace_back(
				R * std::sin(angle),
				R * std::cos(angle),
				0.0f,
				1.0f
			);
		}

		return points;
	}();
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
	if (!parseScaleToken(line[3], scale) || negative_v3(scale))
	{
		Logger::log(LogLevel::ERROR, "Object: invalid scale", line[3]);
		return false;
	}

	PrimitiveShape* shape = new PrimitiveShape(world.objectCounters[SHAPES], objectType);
	glsl::vec3 objectPosition = position;
	glsl::vec3 objectScale = scale;

	shape->basis.coord = objectPosition;
	shape->basis.CreateFromUp(glsl::vec4(direction, 0.f));
	shape->scale = objectScale;

	if (!applyMaterial(*shape, line[4], world))
	{
		Logger::log(LogLevel::ERROR, "Object: invalid material", line[4]);
		delete shape;
		return false;
	}

	// if (line.size() > 5) {
	// 	shape->ho = HIT_LIGHT;

	// 	shape->basis.CreateFromForward(glsl::vec4(direction, 0.f));
	// 	// glsl::vec3 tmpVec3 = shape->basis.k;
	// 	// shape->basis.k = shape->basis.i;
	// 	// shape->basis.i = tmpVec3;

	// 	if (!getFloat(line[5], shape->emissiveStrength))
	// 	{
	// 		Logger::log(LogLevel::ERROR, "Object: invalid ratio");
	// 		delete shape;
	// 		return false;
	// 	}

	// 	if (!getFloat(line[6], shape->emissiveAngle))
	// 	{
	// 		Logger::log(LogLevel::ERROR, "Object: invalid maxAngle");
	// 		delete shape;
	// 		return false;
	// 	}
		
	// 	switch (objectType) {
	// 		case ObjectType::CIRCLE_LIGHT:
	// 			shape->emissionSamplePoints = EmissionSamples::CIRCLE;
	// 			break;
	// 		case ObjectType::SQUARE_LIGHT:
	// 			shape->emissionSamplePoints = EmissionSamples::SQUARE;
	// 			break;
	// 		default:
	// 			break;
	// 	}
		
	// 	shape->emissiveAngle = std::clamp(shape->emissiveAngle, 0.0f, 90.0f);
	// 	shape->cosEmissionAngle = std::cos(shape->emissiveAngle * M_PIf / 180.f);

	// 	Material *material = world.materials[shape->materialIdx];
	// 	material->visibleEmission = material->albedo;
	// 	material->lightingEmission = material->albedo;
	// 	material->emissionIntensity = shape->emissiveStrength;

	// 	world.emissionShapes.push_back(shape);
	// }

	world.shapes.push_back(shape);
	Logger::log(DEBUG, "Create object - OK", line[0]);
	return true;
}

bool createPlane(const Args& line, World& world)
{
	ObjectType objectType;
	if (!resolveObjectType(line[0], objectType))
	{
		Logger::log(LogLevel::ERROR, "Plane: unknown type", line[0]);
		return false;
	}

	if (line.size() != 5)
	{
		Logger::log(LogLevel::ERROR, "Plane: wrong number of arguments", line[0]);
		return false;
	}

	glsl::vec3 position;
	if (!get3Floats(line[1], position))
	{
		Logger::log(LogLevel::ERROR, "Plane: invalid position", line[1]);
		return false;
	}

	glsl::vec3 normal;
	if (!parseDirectionToken(line[2], normal))
	{
		Logger::log(LogLevel::ERROR, "Plane: invalid normal", line[2]);
		return false;
	}

	glsl::vec3 scale;
	if (!parseScaleToken(line[3], scale) || negative_v3(scale))
	{
		Logger::log(LogLevel::ERROR, "Object: invalid scale", line[3]);
		return false;
	}

	Plane* plane = new Plane(world.objectCounters[PLANES]);
	plane->basis.coord = position;
	plane->basis.CreateFromUp(glsl::vec4(normal, 0.f));
	// plane->basis.CreateFromUp(glsl::vec4(plane->basis.k, 0.f));

	// glsl::vec3 tmpV3 = plane->basis.j;
	// plane->basis.j = plane->basis.k;
	// plane->basis.k = tmpV3; 

	plane->basis.i = plane->basis.i * scale.x;
	plane->basis.k = plane->basis.k * scale.z;

	if (!applyMaterial(*plane, line[4], world))
	{
		delete plane;
		return false;
	}

	plane->type = objectType;

	world.planes.push_back(plane);
	Logger::log(DEBUG, "Create plane - OK", line[0]);
	return true;
}

bool createSpherePlane(const Args& line, World& world)
{
	ObjectType objectType;
	if (!resolveObjectType(line[0], objectType))
	{
		Logger::log(LogLevel::ERROR, "Sphere Plane: unknown type", line[0]);
		return false;
	}

	if (line.size() != 4)
	{
		Logger::log(LogLevel::ERROR, "Sphere Plane: wrong number of arguments", line[0]);
		return false;
	}

	glsl::vec3 position;
	if (!get3Floats(line[1], position))
	{
		Logger::log(LogLevel::ERROR, "Sphere Plane: invalid position", line[1]);
		return false;
	}

	// glsl::vec3 normal;
	// if (!parseDirectionToken(line[2], normal))
	// {
	// 	Logger::log(LogLevel::ERROR, "Plane: invalid normal", line[2]);
	// 	return false;
	// }

	glsl::vec3 scale;
	if (!parseScaleToken(line[2], scale) || negative_v3(scale))
	{
		Logger::log(LogLevel::ERROR, "Sphere Plane: invalid scale", line[3]);
		return false;
	}
	// if (objectType == ObjectType::SPLANE)
	// 	scale = scale / 2;

	Plane* plane = new Plane(world.objectCounters[PLANES]);
	plane->basis.coord = position;
	plane->basis.CreateFromUp(glsl::vec4(0.f, 1.f, 0.f, 0.f));

	// glsl::vec3 mtpV3 = plane->basis.j;
	// plane->basis.j = plane->basis.k;
	// plane->basis.k = mtpV3; 

	plane->basis.i = plane->basis.i * scale.x;
	plane->basis.j = plane->basis.j * scale.x;
	plane->basis.k = plane->basis.k * scale.x;
	
	if (!applyMaterial(*plane, line[3], world))
	{
		delete plane;
		return false;
	}

	plane->type = objectType;
	world.planes.push_back(plane);
	Logger::log(DEBUG, "Create Sphere Plane - OK", line[0]);
	return true;
}

bool createCylinderPlane(const Args& line, World& world)
{
	ObjectType objectType;
	if (!resolveObjectType(line[0], objectType))
	{
		Logger::log(LogLevel::ERROR, "Cylinder Plane: unknown type", line[0]);
		return false;
	}

	if (line.size() != 5)
	{
		Logger::log(LogLevel::ERROR, "Cylinder Plane: wrong number of arguments", line[0]);
		return false;
	}

	glsl::vec3 position;
	if (!get3Floats(line[1], position))
	{
		Logger::log(LogLevel::ERROR, "Cylinder Plane: invalid position", line[1]);
		return false;
	}

	glsl::vec3 norm;
	if (!get3Floats(line[2], norm) || glsl::length(norm) < EPS_GEOM)
	{
		Logger::log(LogLevel::ERROR, "Cylinder Plane: invalid normal");
		return false;
	}
	norm = glsl::normalize(norm);

	glsl::vec3 scale;
	if (!parseScaleToken(line[3], scale) || negative_v3(scale))
	{
		Logger::log(LogLevel::ERROR, "Cylinder Plane: invalid scale", line[3]);
		return false;
	}

	Plane* plane = new Plane(world.objectCounters[PLANES]);
	plane->basis.coord = position;
	plane->basis.CreateFromUp(glsl::vec4(norm, 0.f));

	plane->basis.i = plane->basis.i * scale.x;
	plane->basis.j = plane->basis.j * scale.y;
	
	if (!applyMaterial(*plane, line[4], world))
	{
		delete plane;
		return false;
	}

	plane->type = objectType;
	world.planes.push_back(plane);
	Logger::log(DEBUG, "Create Cylinder Plane - OK", line[0]);
	return true;
}

bool createConePlane(const Args& line, World& world)
{
	ObjectType objectType;
	if (!resolveObjectType(line[0], objectType))
	{
		Logger::log(LogLevel::ERROR, "Cone Plane: unknown type", line[0]);
		return false;
	}

	if (line.size() != 5)
	{
		Logger::log(LogLevel::ERROR, "Cone Plane: wrong number of arguments", line[0]);
		return false;
	}

	glsl::vec3 position;
	if (!get3Floats(line[1], position))
	{
		Logger::log(LogLevel::ERROR, "Cone Plane: invalid position", line[1]);
		return false;
	}

	glsl::vec3 norm;
	if (!get3Floats(line[2], norm) || glsl::length(norm) < EPS_GEOM)
	{
		Logger::log(LogLevel::ERROR, "Cylinder Plane: invalid normal");
		return false;
	}
	norm = glsl::normalize(norm);

	glsl::vec3 scale;
	if (!parseScaleToken(line[3], scale) || negative_v3(scale))
	{
		Logger::log(LogLevel::ERROR, "Cylinder Plane: invalid scale", line[3]);
		return false;
	}

	Plane* plane = new Plane(world.objectCounters[PLANES]);
	plane->basis.coord = position;
	plane->basis.CreateFromUp(glsl::vec4(norm, 0.f));

	plane->basis.i = plane->basis.i * scale.x;
	plane->basis.j = plane->basis.j * scale.y;
	
	if (!applyMaterial(*plane, line[4], world))
	{
		delete plane;
		return false;
	}

	plane->type = objectType;
	world.planes.push_back(plane);
	Logger::log(DEBUG, "Create Cone Plane - OK", line[0]);
	return true;
}

// bool createEmitterLight(const Args& line, World& world)
// {
// 	ObjectType objectType;
// 	if (!resolveObjectType(line[0], objectType))
// 	{
// 		Logger::log(LogLevel::ERROR, "Object: unknown type", line[0]);
// 		return false;
// 	}

// 	if (line.size() != 6)
// 	{
// 		Logger::log(LogLevel::ERROR, "Object: wrong number of arguments", line[0]);
// 		return false;
// 	}

// 	glsl::vec3 position;
// 	if (!get3Floats(line[1], position))
// 	{
// 		Logger::log(LogLevel::ERROR, "Object: invalid position", line[1]);
// 		return false;
// 	}

// 	glsl::vec3 direction;
// 	if (!parseDirectionToken(line[2], direction))
// 	{
// 		Logger::log(LogLevel::ERROR, "Object: invalid direction", line[2]);
// 		return false;
// 	}

// 	glsl::vec3 scale;
// 	if (!parseScaleToken(line[3], scale))
// 	{
// 		Logger::log(LogLevel::ERROR, "Object: invalid scale", line[3]);
// 		return false;
// 	}

// 	EmitterLight* light = new EmitterLight(world.objectCounters[SHAPES], objectType);
// 	light->ho = HIT_LIGHT;
// 	glsl::vec3 objectPosition = position;
// 	glsl::vec3 objectScale = scale;

// 	light->basis.coord = objectPosition;
// 	light->basis.CreateFromUp(glsl::vec4(direction, 0.f));
// 	light->scale = objectScale;

// 	if (!applyMaterial(*light, line[4], world))
// 	{
// 		delete light;
// 		return false;
// 	}

// 	if (!getFloat(line[5], light->ratio))
// 	{
// 		Logger::log(LogLevel::ERROR, "AmbianceLight: invalid ratio");
// 		delete light;
// 		return false;
// 	}

// 	world.shapes.push_back(light);
// 	Logger::log(DEBUG, "Create emitter light - OK", line[0]);
// 	return true;
// }

// bool createParallelLight(const Args& line, World& world)
// {
// 	Logger::log(DEBUG, "Create parallel light");
// 	ParallelLight* light = new ParallelLight(world.objectCounters[LIGHTS]);

// 	if (line.size() != 5)
// 	{
// 		Logger::log(LogLevel::ERROR, "ParallelLight: wrong number of arguments");
// 		delete light;
// 		return false;
// 	}

// 	if (!get3Floats(line[1], light->basis.coord))
// 	{
// 		Logger::log(LogLevel::ERROR, "ParallelLight: invalid coordinates");
// 		delete light;
// 		return false;
// 	}

// 	glsl::vec3 norm;
// 	if (!get3Floats(line[2], norm) || glsl::length(norm) < EPS_GEOM)
// 	{
// 		Logger::log(LogLevel::ERROR, "ParallelLight: invalid normal");
// 		delete light;
// 		return false;
// 	}
// 	light->basis.CreateFromUp(glsl::vec4(glsl::normalize(norm), 0.f));

// 	if (!getFloat(line[3], light->ratio))
// 	{
// 		Logger::log(LogLevel::ERROR, "ParallelLight: invalid ratio");
// 		delete light;
// 		return false;
// 	}

// 	if (!get_Color(line[4], light->color.rgba))
// 	{
// 		Logger::log(LogLevel::ERROR, "ParallelLight: invalid color");
// 		delete light;
// 		return false;
// 	}

// 	world.lights.push_back(light);
// 	Logger::log(DEBUG, "Create parallel light - OK");
// 	return true;
// }

bool createObjMesh(const Args& line, World& world)
{
	Logger::log(DEBUG, "Create obj mesh");
	Mesh* mesh = new Mesh(world.objectCounters[SHAPES]);

	// obj coord norm size path
	if (line.size() < 6 || line.size() > 7)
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
	
	glsl::vec3 rotation;
	if (!get3Floats(line[3], rotation))
	{
		Logger::log(LogLevel::ERROR, "Obj Mesh: invalid rotation");
		delete mesh;
		return false;
	}

	float size = 0.f;
	if (!getFloat(line[4], size) || size <= EPS_GEOM)
	{
		Logger::log(LogLevel::ERROR, "Obj Mesh: invalid size");
		delete mesh;
		return false;
	}

	mesh->fileOBJ = line[5];
	if (!mesh->loadOBJ(&world.materials, &world.materialName2Idx))
	{
		delete mesh;
		return false;
	}
	
	if ( line.size() == 7 && mesh->currentMaterilIdx == 0 ) {
		if (!applyMaterial(*mesh, line[6], world))
		{
			delete mesh;
			return false;
		}
		for (size_t& m : mesh->materialIndices) {
			m = mesh->materialIdx;
		}
	}

	mesh->basis.CreateFromUp(glsl::vec4(glsl::normalize(norm), 0.f));

	mesh->Rotate(mesh->basis.i, rotation.x * M_PIf / 180.f);
	mesh->Rotate(mesh->basis.j, rotation.y * M_PIf / 180.f);
	mesh->Rotate(mesh->basis.k, rotation.z * M_PIf / 180.f);

	mesh->basis.i = mesh->basis.i * size;
	mesh->basis.j = mesh->basis.j * size;
	mesh->basis.k = mesh->basis.k * size;
	mesh->transform();

	world.shapes.push_back(mesh);
	Logger::log(DEBUG, "Create obj mesh - OK");
	return true;
}
