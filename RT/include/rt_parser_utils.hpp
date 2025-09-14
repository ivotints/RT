#pragma once

#include <string>
#include <fstream>
#include <vector>

bool getCoord(Vector3&, std::stringstream&);
bool getVector3(Vector3&, std::stringstream&);
bool getBasis(Basis&, std::stringstream&);
bool getColor(RGBA8&, std::stringstream&);
bool getMaterial(std::string&, std::stringstream&);
