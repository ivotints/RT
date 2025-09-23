#pragma once

// struct alignas(16) Vector2i {
// 	int x, y;

// 	Vector2i() : x(0), y(0) {}
// 	Vector2i(int _x, int _y)
// 		: x(_x), y(_y) {}
// };

struct alignas(16) Vector3i {
	int x, y, z, pad;

	Vector3i() : x(0), y(0), z(0), pad(0) {}
	Vector3i(int _x, int _y, int _z, int _pad = 0)
		: x(_x), y(_y), z(_z), pad(_pad) {}
};

struct alignas(16) Vector4i {
	int x, y, z, w;

	Vector4i() : x(0), y(0), z(0), w(0) {}
	Vector4i(int _x, int _y, int _z, int _w)
		: x(_x), y(_y), z(_z), w(_w) {}
};
