#pragma once

#include <string>
#include <fstream>
#include <vector>

bool getVector4_Point(Vector4&, std::stringstream&);
bool getVector4_Direction(Vector4&, std::stringstream&);
bool getUpBasis(Basis&, std::stringstream&);
bool getForwardBasis(Basis&, std::stringstream&);
bool getColor(RGBA8&, std::stringstream&);
bool getMaterial(std::string&, std::stringstream&);
