#pragma once

#include "GLSL/glsl.hpp"
#include "SDL3/SDL.h"
#include "flags.hpp"
#include "frame_buffer.hpp"

class Camera;
class Shape;

class RT_Renderer
{
private:
	SDL_Renderer* renderer;
	SDL_Texture* frameTexture = nullptr;
	void* pixels = nullptr;
	int	pitch = 0;
	FrameBuffer frame_buffer;
public:
	RT_Renderer(SDL_Renderer*);
	virtual ~RT_Renderer();

	SDL_Texture* getTexture();
	Flags flags;
	bool isValid();
	bool resize();
	bool beginFrame();
	bool renderMesh(Camera*, Shape*);
	bool renderMesh(Camera*, Shape*, size_t, size_t);
	SDL_Texture* endFrame();
};
