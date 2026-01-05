#pragma once

#include "draw.inl"

void drawVertices(FrameBuffer*, std::vector<VectorI4>&, Uint32);

void drawTriangles(FrameBuffer*, std::vector<VectorI4>&, std::vector<VectorI3>&, Uint32);
