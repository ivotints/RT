#pragma once

#include <functional>
#include <string>
#include <vector>
#include <charconv>              // for std::from_chars
#include <cmath>                 // isnan/isinf

#include "world.hpp"
#include "logger.hpp"
#include "ambiance_light.hpp"
#include "direct_light.hpp"

using Args = std::vector<std::string>;

bool parseRT(const char *path, World &world);
void ensureMaterialPlaceholders(World& world);

bool setRT(const Args& line, World& world);

bool createCamera(const Args& line, World& world);
bool createAmbianceLight(const Args& line, World& world);
bool createDirectLight(const Args& line, World& world);
bool createParallelLight(const Args& line, World& world);

bool createObject(const Args& line, World& world);
bool createPlane(const Args& line, World& world);
bool createSpherePlane(const Args& line, World& world);
bool createCylinderPlane(const Args& line, World& world);
bool createConePlane(const Args& line, World& world);
// bool createEmitterLight(const Args& line, World& world);
bool createObjMesh(const Args& line, World& world);

bool getFloat(const std::string &token, float &out);
bool get3Floats(const std::string &token, glsl::vec3 &out);
bool getSize_t(const std::string &token, size_t &out);
bool getInt(const std::string &token, int &out);
bool get_Color(const std::string &token, _Color &out);

inline bool negative_v3 (glsl::vec3 v3) {
	return v3.x <= FLT_EPSILON && v3.y <= FLT_EPSILON && v3.z <= FLT_EPSILON;
}