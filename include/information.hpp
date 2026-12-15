#pragma once

#include "graphics.hpp"
#include "object.hpp"

class Information
{
public:
	Information();
	virtual ~Information();

	bool init(SDL_Renderer*);
	void setText(Object*);
};
