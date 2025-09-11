#include "color.hpp"

Color::Color()
{
}

Color::Color(RGBA _rgba) : rgba(_rgba)
{}

Color::Color(Uint8 _r, Uint8 _g, Uint8 _b, Uint8 _a)
{
	this->set(_r, _g, _b, _a);
}

Color::~Color()
{
}

void Color::set(RGBA _rgba) {
	this->rgba = _rgba;
}

void Color::set(Uint8 _r, Uint8 _g, Uint8 _b, Uint8 _a) {
	this->rgba.r = _r;
	this->rgba.g = _g;
	this->rgba.b = _b;
	this->rgba.a = _a;
}
