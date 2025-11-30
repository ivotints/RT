#pragma once

namespace glsl {
	// vec<2>
	CUDA_DEVICE inline vec<2>::vec() :
		x(0.f), y(0.f)
	{};

	CUDA_DEVICE inline vec<2>::vec(float _x, float _y) :
		x(_x), y(_y)
	{}

	CUDA_DEVICE inline vec<2>::vec(float f[2]) :
		x(f[0]), y(f[1])
	{};

	CUDA_DEVICE inline vec<2>::vec(const vec2& v) :
		x(v.x), y(v.y)
	{};

	CUDA_DEVICE inline vec<2>::vec(float scalar) :
		x(scalar), y(scalar)
	{};

	CUDA_DEVICE inline vec<2>::vec(const vec3& v) :
		x(v.x), y(v.y)
	{};

	CUDA_DEVICE inline vec<2>::vec(const vec4& v) :
		x(v.x), y(v.y)
	{};

	// vec<3>
	CUDA_DEVICE inline vec<3>::vec() :
		x(0.f), y(0.f), z(0.f)
	{};

	CUDA_DEVICE inline vec<3>::vec(float _x, float _y, float _z) :
		x(_x), y(_y), z(_z)
	{};

	CUDA_DEVICE inline vec<3>::vec(float f[3]) :
		x(f[0]), y(f[1]), z(f[2])
	{};

	CUDA_DEVICE inline vec<3>::vec(const vec3& v) :
		x(v.x), y(v.y), z(v.z)
	{};

	CUDA_DEVICE inline vec<3>::vec(float scalar) :
		x(scalar), y(scalar), z(scalar)
	{};

	CUDA_DEVICE inline vec<3>::vec(const vec2& v, float _z) :
		x(v.x), y(v.y), z(_z)
	{};

	CUDA_DEVICE inline vec<3>::vec(float _x, const vec2& v) :
		x(_x), y(v.x), z(v.y)
	{};

	CUDA_DEVICE inline vec<3>::vec(const vec4& v) :
		x(v.x), y(v.y), z(v.z)
	{};

	// vec<4>
	CUDA_DEVICE inline vec<4>::vec() :
		x(0.f), y(0.f), z(0.f), w(0.f)
	{};

	CUDA_DEVICE inline vec<4>::vec(float _x, float _y, float _z, float _w) :
		x(_x), y(_y), z(_z), w(_w)
	{};

	CUDA_DEVICE inline vec<4>::vec(float f[4]) :
		x(f[0]), y(f[1]), z(f[2]), w(f[3])
	{};

	CUDA_DEVICE inline vec<4>::vec(const vec4& v)  :
		x(v.x), y(v.y), z(v.z), w(v.w)
	{};

	CUDA_DEVICE inline vec<4>::vec(float scalar) :
		x(scalar), y(scalar), z(scalar), w(scalar)
	{};

	CUDA_DEVICE inline vec<4>::vec(const vec3& v, float _w) :
		x(v.x), y(v.y), z(v.z), w(_w)
	{};

	CUDA_DEVICE inline vec<4>::vec(float _x, const vec3& v) :
		x(_x), y(v.x), z(v.y), w(v.z)
	{};

	CUDA_DEVICE inline vec<4>::vec(const vec2& v, float _z, float _w) :
		x(v.x), y(v.y), z(_z), w(_w)
	{};

	CUDA_DEVICE inline vec<4>::vec(float _x, float _y, const vec2& v) :
		x(_x), y(_y), z(v.x), w(v.y)
	{};
}
