#pragma once

#include <vector>
#include <map>
#include "logger.hpp"
#include "camera.hpp"
#include "light.hpp"
#include "shape.hpp"
#include "material.hpp"

struct Scene
{
	std::vector<Camera*> cameras;
	std::vector<Light*> lights;
	std::vector<Shape*> shapes;
	std::map<std::string, Material*> materials;
};

template <typename T>
void deleteVElements(T& vector) {
	typename T::iterator it = vector.begin();
	for (; it != vector.end(); ++it) {
		delete *it;
	}
	vector.clear();
}

template <typename T>
void deleteMElements(T& map) {
	typename T::iterator it = map.begin();
	for (; it != map.end(); ++it) {
		delete it->second;
	}
	map.clear();
}

