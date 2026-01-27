#pragma once

#include "logger.hpp"
#include "graphics.hpp"

#define PIXEL_FORMAT SDL_PIXELFORMAT_RGBA8888 

struct _Color {
	union {
		struct { Uint8 r, g, b, a; };
		Uint8 data[4];
		Uint32 abgr;
	};

	_Color() : r(0), g(0), b(0), a(0) {}
	_Color(Uint8 _r, Uint8 _g, Uint8 _b, Uint8 _a = 0)
		: r(_r), g(_g), b(_b), a(_a) {}
};

// inline void checkColor(_Color& rgba) {
// 	rgba.r = rgba.r < 0 ? 0 : rgba.r > 255 ? 255 : rgba.r;
// 	rgba.r = rgba.g < 0 ? 0 : rgba.g > 255 ? 255 : rgba.g;
// 	rgba.r = rgba.b < 0 ? 0 : rgba.b > 255 ? 255 : rgba.b;
// 	rgba.r = rgba.a < 0 ? 0 : rgba.a > 255 ? 255 : rgba.a;
// }

class Color
{
private:
public:
	_Color rgba;
	Color();
	Color(_Color);
	Color(Sint8, Sint8, Sint8, Sint8);
	virtual ~Color();

	void add(Sint8, Sint8, Sint8, Sint8);
	void add(_Color);
	void add(Sint8);
	void add(Sint8, Sint8, Sint8);

	Uint32 getPixelFormat();
	void setPixelFormat(Uint32);
};
