#pragma once

#include <cfloat>
#include "SDL3/SDL.h"

class FrameBuffer
{
private:
public:
	FrameBuffer();
	virtual ~FrameBuffer();

	int		width;
	int		height;
	int		pitch;
	Uint32*	pixels;
	float*	depth;

	void create(int, int);
	void remove();
	void clear(Uint32 = 0xFF7F7F7F, float = FLT_MAX);
	void putPixel(int, int, float, Uint32);
};
