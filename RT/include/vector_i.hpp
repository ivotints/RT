#pragma once
#include <ostream>
#include "ANSI_color_codes.hpp"

template<int L>
struct VectorI;
typedef VectorI<2> VectorI2;
typedef VectorI<3> VectorI3;
typedef VectorI<4> VectorI4;

template<>
struct VectorI<2> {
	union {
		struct { int x, y; };
		int data[2];
	};

	VectorI() : x(0), y(0) {}
	VectorI(int _x, int _y)
		: x(_x), y(_y) {}
};

template<>
struct alignas(16) VectorI<3> {
	union {
		struct { int x, y, z, pad; };
		int data[4];
	};

	VectorI() : x(0), y(0), z(0), pad(0) {}
	VectorI(int _x, int _y, int _z, int _pad = 0)
		: x(_x), y(_y), z(_z), pad(_pad) {}
};

template<>
struct alignas(16) VectorI<4> {
	union {
		struct { int x, y, z, w; };
		int data[4];
	};

	VectorI() : x(0), y(0), z(0), w(0) {}
	VectorI(int _x, int _y, int _z, int _w = 0)
		: x(_x), y(_y), z(_z), w(_w) {}
};

template <int L>
std::ostream& operator<<(std::ostream& os, const VectorI<L>& v) {
	std::string	color[4] = {RED, GRN, BLU, YEL};
	os << "(";
	for (int i = 0; i < L; ++i) {
		os << color[i] << v.data[i];
		if (i < L - 1)
			os << RESET << ", ";
	}
	os << RESET << ")";
	return os;
};
