#pragma once

#include "GLSL/glsl.hpp"
#include "SDL3/SDL.h"
#include "flags.hpp"
#include "frame_buffer.hpp"
#include "camera.hpp"

#define THREADS 32
#define MAX_DEPTH 12
#define SAMPLES 1024
// #define MAX_DEPTH 12
// #define SAMPLES 32

class Camera;
class Shape;
class AppWindow;

class RT_Renderer
{
private:
	AppWindow& appWin;
	SDL_Renderer* renderer;
	SDL_Texture* finalFrameTexture = nullptr;
	SDL_Texture* meshFrameTexture = nullptr;
	SDL_Texture* rtFrameTexture = nullptr;
	void* pixels = nullptr;
	int	pitch = 0;
	FrameBuffer finalFrameBuffer;
	FrameBuffer meshFrameBuffer;
	FrameBuffer rtFrameBuffer;
	Camera* camera = nullptr;
public:
	RT_Renderer(AppWindow&, SDL_Renderer*);
	virtual ~RT_Renderer();

	// SDL_Texture* getMeshTexture();
	FrameBuffer* getMeshFrameBuffer();
	FrameBuffer* getFinalFrameBuffer();
	SDL_Texture* getFrameTexture();
	Flags flags;
	bool isValid();
	bool resize();

	bool beginFrame(FrameBuffer&);
	SDL_Texture* endFrame(SDL_Texture*, FrameBuffer&);

	bool renderMesh(Shape*);
	bool renderMesh(Shape*, size_t, size_t);

	void renderTile(int, int, int, int);
	void renderScene(int);

	bool blendFrame(FrameBuffer&, FrameBuffer&);

	bool renderFinal();
};
