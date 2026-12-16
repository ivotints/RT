#pragma once

#include <vector>
#include <map>
#include "basis.hpp"
#include "camera.hpp"
#include "light.hpp"
#include "shape.hpp"
#include "plane.hpp"
#include "material.hpp"

class BVH;

enum ObjectGroup { CAMERAS, LIGHTS, SHAPES, PLANES };

class World
{
private:
	Uint16 flags;
public:
	std::vector<Camera*> cameras;
	std::vector<Light*> lights;
	std::vector<Shape*> shapes;
	std::vector<Shape*> emissionShapes;
	std::vector<size_t> shapesIndices;
	std::vector<Plane*> planes;
	std::vector<Material*> materials;
	std::map<std::string, size_t> materialName2Idx;
	BVH bvh;
	std::map<ObjectGroup, size_t> objectCounters;

	std::size_t active_camera = 0;
	std::size_t active_shape = 0;
	std::size_t active_plane = 0;
	std::size_t active_light = 0;
	glsl::vec4 ambientColor = glsl::vec4(0.f);
	float ambientStrength = 0.f;
	bool waveNormalsEnabled = false;
	bool checkerPatternEnabled = false;
	bool marblePatternEnabled = false;
	bool perlinNoiseEnabled = false;

	int threads_N = 32;
	int samples = 16;
	int max_depth = 8;
	int rr = 4;

	World();
	virtual ~World();

	void setFlag(Uint16);
	void resetFlag(Uint16);
	bool isFlagSet(Uint16);
	bool toggleFlag(Uint16);
};
