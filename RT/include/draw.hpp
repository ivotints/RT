#pragma once

#include "draw.inl"

void drawVertices(SDL_Surface*, std::vector<VectorI4>&, Uint32);

void drawTriangles(SDL_Surface*, std::vector<VectorI4>&, std::vector<VectorI3>&, Uint32);
