#pragma once

#include "GLSL/glsl.hpp"
#include "SDL3/SDL.h"
#include "flags.hpp"
#include "frame_buffer.hpp"
#include "camera.hpp"

class Camera;
class Shape;
class AppWindow;

class RT_Renderer
{
private:
	AppWindow& appWin;
	SDL_Renderer* renderer;
	SDL_Texture* frameTexture = nullptr;
	SDL_Texture* meshFrameTexture = nullptr;
	SDL_Texture* rtFrameTexture = nullptr;
	void* pixels = nullptr;
	int	pitch = 0;
	FrameBuffer meshFrameBuffer;
	FrameBuffer rtFrameBuffer;
	Camera* camera = nullptr;
public:
	RT_Renderer(AppWindow&, SDL_Renderer*);
	virtual ~RT_Renderer();

	SDL_Texture* getMeshTexture();
	FrameBuffer* getMeshFrameBuffer();
	SDL_Texture* getFrameTexture();
	Flags flags;
	bool isValid();
	bool resize();

	bool meshBeginFrame();
	bool renderMesh(Shape*);
	bool renderMesh(Shape*, size_t, size_t);
	SDL_Texture* meshEndFrame();

	bool rtBeginFrame();
	void renderTile(int, int, int, int);
	void renderScene(int);
	SDL_Texture* rtEndFrame();

	bool renderFinal();
};
