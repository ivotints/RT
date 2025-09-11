#pragma once

#include <string>
#include <fstream>
#include <vector>
#include "color.hpp"

bool getCoord(Vector3&, std::stringstream&);
bool getVector3(Vector3&, std::stringstream&);
bool getBasis(Basis&, std::stringstream&);
bool getColor(Color&, std::stringstream&);
