#pragma once

#include <vector>
#include <map>
#include "basis.hpp"
#include "camera.hpp"
#include "light.hpp"
#include "shape.hpp"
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
	std::vector<size_t> shapesIndices;
	std::vector<Shape*> planes;
	std::vector<Material*> materials;
	std::map<std::string, size_t> materialName2Idx;
	BVH bvh;
	std::map<ObjectGroup, size_t> objectCounters;

	World();
	virtual ~World();

	void setFlag(Uint16);
	void resetFlag(Uint16);
	bool isFlagSet(Uint16);
	bool toggleFlag(Uint16);
};
