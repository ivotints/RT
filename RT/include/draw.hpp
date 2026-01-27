#pragma once

#include "draw.inl"

#define BVH_START_COLOR 0x0000FFFF
#define BVH_PLUS_COLOR 10

// void drawVertices(FrameBuffer*, std::vector<VectorI4>&, Uint32);

// void drawTriangles(FrameBuffer*, std::vector<VectorI4>&, std::vector<VectorI3>&, Uint32);

void drawBVH (AppWindow*, const BVHNode*, int = 0, int = 10);