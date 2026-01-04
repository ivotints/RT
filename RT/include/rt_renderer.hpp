#pragma once

#include "GLSL/glsl.hpp"
#include "SDL3/SDL.h"
#include "flags.hpp"

class RT_Renderer
{
private:
	SDL_Renderer* p_renderer;
	SDL_Texture* frameTexture = nullptr;
	void* pixels = nullptr;
	int	pitch = 0;
public:
	RT_Renderer(SDL_Renderer*);
	virtual ~RT_Renderer();

	Flags flags;
	bool isValid();
	bool resize();
	bool beginFrame();
	bool renderMesh();
	SDL_Texture* endFrame();
};
