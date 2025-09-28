#pragma once

namespace glsl {
	CUDA_DEVICE inline vec<2>::vec(const vec3& v) :
		x(v.x), y(v.y)
	{};

	CUDA_DEVICE inline vec<2>::vec(const vec4& v) :
		x(v.x), y(v.y)
	{};

	CUDA_DEVICE inline vec<3>::vec(const vec2& v, float _z)
		: x(v.x), y(v.y), z(_z)
	{};

	CUDA_DEVICE inline vec<3>::vec(float _x, const vec2& v)
		: x(_x), y(v.x), z(v.y)
	{};

	CUDA_DEVICE inline vec<3>::vec(const vec4& v)
		: x(v.x), y(v.y), z(v.z)
	{};

	CUDA_DEVICE inline vec<4>::vec(const vec3& v, float _w)
		: x(v.x), y(v.y), z(v.z), w(_w)
	{};

	CUDA_DEVICE inline vec<4>::vec(float _x, const vec3& v)
		: x(_x), y(v.x), z(v.y), w(v.z)
	{};

	CUDA_DEVICE inline vec<4>::vec(const vec2& v, float _z, float _w)
		: x(v.x), y(v.y), z(_z), w(_w)
	{};

	CUDA_DEVICE inline vec<4>::vec(float _x, float _y, const vec2& v)
		: x(_x), y(_y), z(v.x), w(v.y)
	{};
}
