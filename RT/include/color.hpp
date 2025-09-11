#pragma once

#include "logger.hpp"
#include "graphics.hpp"

class Color
{
private:
public:
	RGBA rgba;

	Color();
	Color(RGBA);
	Color(Uint8, Uint8, Uint8, Uint8);
	~Color();
	
	void set(RGBA);
	void set(Uint8, Uint8, Uint8, Uint8);
};
