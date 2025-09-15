#pragma once

#include "graphics.hpp"
#include "vector4.hpp"

class Basis
{
private:
public:
	Vector4 i = {1.f, 0.f, 0.f, 0.f};
	Vector4 j = {0.f, 1.f, 0.f, 0.f};
	Vector4 k = {0.f, 0.f, 1.f, 0.f};
	Vector4 coord = {0.f, 0.f, 0.f, 1.f};
	Vector4 coord_w = {0.f, 0.f, 0.f, 1.f};
	Vector4 coord_c = {0.f, 0.f, 0.f, 1.f};

	Basis();
	Basis(float, float, float);
	Basis(Vector4&);
	Basis(Vector4);
	Basis(Vector4&, float, float, float);
	~Basis();

	void create(Vector4);
	void rotate(Vector4&, float);
};
