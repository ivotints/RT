#pragma once

#include <algorithm>
#include "GLSL/glsl.hpp"
#include "logger.hpp"
#include "graphics.hpp"

#define PIXEL_FORMAT SDL_PIXELFORMAT_RGBA8888 

struct _Color {
	union {
		struct { Uint8 a, b, g, r; };
		Uint8 data[4];
		Uint32 abgr;
	};

	_Color() : a(0), b(0), g(0), r(0) {}
	_Color(Uint32 _c) : abgr (_c) {}
	_Color(Uint8 _r, Uint8 _g, Uint8 _b, Uint8 _a = 0)
		: a(_a), b(_b), g(_g), r(_r) {} 
};

typedef glsl::vec4 Colorf;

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
	Color(Uint32);
	Color(Uint8);
	Color(Uint8, Uint8, Uint8, Uint8);
	virtual ~Color();

	void add(Sint8, Sint8, Sint8, Sint8);
	void add(_Color);
	void add(Sint8);
	void add(Sint8, Sint8, Sint8);

	Uint32 getPixelFormat();
	void setPixelFormat(Uint32);

	// inline static glsl::vec3 colorToVec3(const Color& color) {
	// 	return glsl::vec3(
	// 		color.rgba.r / 255.0f,
	// 		color.rgba.g / 255.0f,
	// 		color.rgba.b / 255.0f
	// 	);
	// }

	inline static glsl::vec4 Color2Colorf(const Color& color) {
		return glsl::vec4(
			color.rgba.r / 255.0f,
			color.rgba.g / 255.0f,
			color.rgba.b / 255.0f,
			color.rgba.a / 255.0f
		);
	}

	// inline static Color vec3ToColor(const glsl::vec3& color) {
	// 	return Color(
	// 		static_cast<Uint8>(std::clamp(color.x, 0.0f, 1.0f) * 255.0f),
	// 		static_cast<Uint8>(std::clamp(color.y, 0.0f, 1.0f) * 255.0f),
	// 		static_cast<Uint8>(std::clamp(color.z, 0.0f, 1.0f) * 255.0f),
	// 		0xFF
	// 	);
	// }

	inline static Color Colorf2Color(const glsl::vec4& color) {
		return Color(
			static_cast<Uint8>(std::clamp(color.r, 0.0f, 1.0f) * 255.0f),
			static_cast<Uint8>(std::clamp(color.g, 0.0f, 1.0f) * 255.0f),
			static_cast<Uint8>(std::clamp(color.b, 0.0f, 1.0f) * 255.0f),
			static_cast<Uint8>(std::clamp(color.a, 0.0f, 1.0f) * 255.0f)
		);
	}
};
