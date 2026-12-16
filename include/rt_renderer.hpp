#pragma once

#include <atomic>
#include <mutex>
#include <thread>
#include <vector>
#include "GLSL/glsl.hpp"
#include "SDL3/SDL.h"
#include "flags.hpp"
#include "frame_buffer.hpp"
#include "camera.hpp"

// #define THREADS 32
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
	void* pixels = nullptr;
	int	pitch = 0;
	FrameBuffer finalFrameBuffer;
	FrameBuffer meshFrameBuffer;
	FrameBuffer rtFrameBuffer;
	Camera* camera = nullptr;
	std::thread renderThread;
	std::vector<glsl::vec4> accumulatedRadiance;
	std::vector<glsl::vec4> accumulatedRightRadiance;
	bool renderEnabled = false;
	bool sepiaEnabled = false;
	bool supersamplingEnabled = false;
	bool celShadingEnabled = false;
	bool stereoscopyEnabled = false;
	std::atomic<bool> renderRunning{false};
	std::atomic<bool> renderStop{false};
	std::atomic<bool> passReady{false};
	std::atomic<int> completedSamples{0};
	std::atomic<float> renderProgress{0.0f};
	std::atomic<int> updateLineY{0};
	std::mutex frameMutex;
	void runProgressiveRender(int);
	void renderProgressiveTile(int, int, int, int, int, int);
	void toggleWorldEffect(bool&, int);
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
	void startRender(int);
	void stopRender();
	void toggleRender(int);
	bool isRenderEnabled() const;
	bool isRendering() const;
	float getRenderProgress() const;
	bool isSepiaEnabled() const;
	bool isSupersamplingEnabled() const;
	bool isCelShadingEnabled() const;
	bool isStereoscopyEnabled() const;
	bool isWaveNormalsEnabled() const;
	bool isCheckerPatternEnabled() const;
	bool isMarblePatternEnabled() const;
	bool isPerlinNoiseEnabled() const;
	void toggleSepia();
	void toggleSupersampling(int);
	void toggleCelShading();
	void toggleStereoscopy(int);
	void toggleWaveNormals(int);
	void toggleCheckerPattern(int);
	void toggleMarblePattern(int);
	void togglePerlinNoise(int);

	bool blendFrame(FrameBuffer&, FrameBuffer&);

	bool renderFinal();
};
