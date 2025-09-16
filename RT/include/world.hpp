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
	Uint16 flags;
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

	void setFlag(Uint16);
	void resetFlag(Uint16);
	bool isFlagSet(Uint16);
	bool toggleFlag(Uint16);

	void setTransform();
	bool isChanged();
	void setChanged(bool);

	void Transform();
	void drawObjects(SDL_Surface*);
};
