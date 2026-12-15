#pragma once

namespace glsl {
	// vec<2>
	inline vec<2>::vec() :
		x(0.f), y(0.f)
	{};

	inline vec<2>::vec(float _x, float _y) :
		x(_x), y(_y)
	{}

	inline vec<2>::vec(float f[2]) :
		x(f[0]), y(f[1])
	{};

	inline vec<2>::vec(const vec2& v) :
		x(v.x), y(v.y)
	{};

	inline vec<2>::vec(float scalar) :
		x(scalar), y(scalar)
	{};

	inline vec<2>::vec(const vec3& v) :
		x(v.x), y(v.y)
	{};

	inline vec<2>::vec(const vec4& v) :
		x(v.x), y(v.y)
	{};

	// vec<3>
	inline vec<3>::vec() :
		x(0.f), y(0.f), z(0.f)
	{};

	inline vec<3>::vec(float _x, float _y, float _z) :
		x(_x), y(_y), z(_z)
	{};

	inline vec<3>::vec(float f[3]) :
		x(f[0]), y(f[1]), z(f[2])
	{};

	inline vec<3>::vec(const vec3& v) :
		x(v.x), y(v.y), z(v.z)
	{};

	inline vec<3>::vec(float scalar) :
		x(scalar), y(scalar), z(scalar)
	{};

	inline vec<3>::vec(const vec2& v, float _z) :
		x(v.x), y(v.y), z(_z)
	{};

	inline vec<3>::vec(float _x, const vec2& v) :
		x(_x), y(v.x), z(v.y)
	{};

	inline vec<3>::vec(const vec4& v) :
		x(v.x), y(v.y), z(v.z)
	{};

	// vec<4>
	inline vec<4>::vec() :
		x(0.f), y(0.f), z(0.f), w(0.f)
	{};

	inline vec<4>::vec(float _x, float _y, float _z, float _w) :
		x(_x), y(_y), z(_z), w(_w)
	{};

	inline vec<4>::vec(float f[4]) :
		x(f[0]), y(f[1]), z(f[2]), w(f[3])
	{};

	inline vec<4>::vec(const vec4& v)  :
		x(v.x), y(v.y), z(v.z), w(v.w)
	{};

	inline vec<4>::vec(float scalar) :
		x(scalar), y(scalar), z(scalar), w(scalar)
	{};

	inline vec<4>::vec(const vec3& v, float _w) :
		x(v.x), y(v.y), z(v.z), w(_w)
	{};

	inline vec<4>::vec(float _x, const vec3& v) :
		x(_x), y(v.x), z(v.y), w(v.z)
	{};

	inline vec<4>::vec(const vec2& v, float _z, float _w) :
		x(v.x), y(v.y), z(_z), w(_w)
	{};

	inline vec<4>::vec(float _x, float _y, const vec2& v) :
		x(_x), y(_y), z(v.x), w(v.y)
	{};

	#ifdef SSE4_1
		inline vec<4>::vec(__m128 _m) :
			m(_m)
		{};
	#endif
}
