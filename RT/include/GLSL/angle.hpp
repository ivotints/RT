#pragma once
#include "glsl.hpp"

/**
 * @brief Converts degrees to radians
 * @tparam degrees (float)
 * @return (π / 180) · degrees
*/
inline float radians(float degrees) {
	return (M_PI / 180.f) * degrees;
}

/*
Converts radians to degrees, i.e., (180 / π) · radians.
*/
/**
 * @brief Converts radians to degrees
 * @tparam radians (float)
 * @return (180 / π) · radians
*/
inline float degrees(float radians) {
	return (180.f / M_PI) * radians;
}
