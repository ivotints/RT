#pragma once

#include <vector>
#include <map>
#include "basis.hpp"
#include "matrix4.hpp"
#include "camera.hpp"
#include "light.hpp"
#include "shape.hpp"
#include "material.hpp"

class World
{
private:
	Basis basis;
	Matrix4 transform;
	bool changed = false;
public:
	std::vector<Camera*> cameras;
	std::vector<Light*> lights;
	std::vector<Shape*> shapes;
	std::map<std::string, Material*> materials;

	World();
	~World();

	void setTransform();
	bool isChanged();
	void setChanged(bool);
};
