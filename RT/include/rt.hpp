#pragma once

#include <vector>
#include <map>
#include "logger.hpp"
#include "world.hpp"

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

