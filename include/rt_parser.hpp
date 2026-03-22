#pragma once

#include <functional>
#include <string>
#include <charconv>              // for std::from_chars
#include <cmath>                 // isnan/isinf

#include "world.hpp"
#include "logger.hpp"
#include "ambiance_light.hpp"
#include "direct_light.hpp"

bool parseRT(const char *path, World &world);
std::vector<std::vector<std::string>> readFile(const char *path);

bool createCamera(std::vector<std::string> line, World& world);
bool createAmbianceLight(std::vector<std::string> line, World& world);
bool createDirectLight(std::vector<std::string> line, World& world);

bool createPlane(std::vector<std::string> line, World& world);
bool createSphereShape(std::vector<std::string> line, World& world);
bool createCylinderShape(std::vector<std::string> line, World& world);
bool createParallelLight(std::vector<std::string> line, World& world);
bool createObjMesh(std::vector<std::string> line, World& world);

bool getFloat(const std::string &token, float &out);
bool get3Floats(const std::string &token, glsl::vec3 &out);
bool get_Color(const std::string &token, _Color &out);
