#include <random>
#include "RNG.hpp"

RNG::RNG(uint32_t seed)
	: m_engine(seed)
	, m_floatDist(0.0f, 1.0f)
{
}

float RNG::nextFloat()
{
	return m_floatDist(m_engine);
}

uint32_t RNG::nextUInt()
{
	return m_engine();
}
