#include "color.hpp"

Color::Color()
{}

Color::Color(_Color _rgba) :
	rgba(_rgba)
{}

Color::Color(Uint32 _c) : rgba(_Color(_c))
{}

Color::Color(Uint8 c) :
	rgba(_Color(c, c, c, c))
{}

Color::Color(Uint8 _r, Uint8 _g, Uint8 _b, Uint8 _a) :
	rgba(_Color(_r, _g, _b, _a))
{}

Color::~Color()
{}

void Color::add(Sint8 _r, Sint8 _g, Sint8 _b, Sint8 _a) {
	rgba.r += _r;
	rgba.g += _g;
	rgba.b += _b;
	rgba.a += _a;
}

void Color::add(_Color vi) {
	rgba.r += vi.r;
	rgba.g += vi.g;
	rgba.b += vi.b;
	rgba.a += vi.a;
}

void Color::add(Sint8 n) {
	rgba.r += n;
	rgba.g += n;
	rgba.b += n;
	rgba.a += n;
}

void Color::add(Sint8 r_, Sint8 g_, Sint8 b_) {
	rgba.r += r_;
	rgba.g += g_;
	rgba.b += b_;
}

Uint32 Color::getPixelFormat() {
	Uint32 result = rgba.r << 8;
	result = (result | rgba.g) << 8;
	result = (result | rgba.b) << 8;
	result = result | rgba.a;
	return result;
	// return rgba.rgba;
}

 void Color::setPixelFormat(Uint32 c) {
	rgba.r = c >> 24;
	rgba.g = c >> 16;
	rgba.b = c >> 8;
	rgba.a = c;
}
