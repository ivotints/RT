#pragma once

#include <cstdint>
#include <random>

class RNG
{
public:
	explicit RNG(uint32_t seed = std::random_device{}());

	// Возвращает число в диапазоне [0; 1)
	float nextFloat();

	// Возвращает случайное uint32_t
	uint32_t nextUInt();

private:
	std::mt19937 m_engine;
	std::uniform_real_distribution<float> m_floatDist;
};
