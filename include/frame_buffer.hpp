#pragma once

#include <cfloat>
#include "SDL3/SDL.h"
#include "GLSL/glsl.hpp"
#include "graphics.hpp"
#include "flags.hpp"
#include "color.hpp"

#define FB_CHANGED 0x00000001

#define FRAMEBUFFER_BACKGROUND_COLOR 0x00000000

typedef glsl::vec4 Colorf;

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
	Flags	flags;

	void create(int, int);
	void remove();
	void clear(Uint32 = FRAMEBUFFER_BACKGROUND_COLOR, float = FLT_MAX);
	void setPixel(int, int, float, Uint32);
	void setPixel(int, int, Colorf&);
	void setPixel(int, int, Color&);
};
