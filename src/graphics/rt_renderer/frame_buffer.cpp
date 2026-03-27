#include <algorithm>
#include "frame_buffer.hpp"
#include "GLSL/glsl.hpp"

FrameBuffer::FrameBuffer() : 
	width(0), height(0), pitch(0), pixels(nullptr), depth(nullptr)
{}

FrameBuffer::~FrameBuffer()
{
	remove();
}

void FrameBuffer::create(int width_, int height_) {
	if (width_ <= 0 || height_ <= 0) return;
	remove();
	width = width_;
	height = height_;
	pitch = width;

	pixels = new Uint32[width * height];
	depth  = new float[width * height];
}

void FrameBuffer::remove() {
	if (pixels) {
		delete[] pixels;
		pixels = nullptr;
	}
	if (depth) {
		delete[] depth;
		depth = nullptr;
	}
}

void FrameBuffer::clear(Uint32 color, float depthValue)
{
	std::fill(pixels, pixels + width * height, color);
	std::fill(depth,  depth  + width * height, depthValue);
}

void FrameBuffer::setPixel(int x, int y, float ndc_z, Uint32 color)
{
	if (x < 0 || x >= width || y < 0 || y >= height)
		return;

	int index = y * pitch + x;

	// smaller ndc_z = closer to camera
	if (ndc_z < depth[index])
	{
		depth[index] = ndc_z;
		pixels[index] = color;
	}
}

void FrameBuffer::setPixel(int x, int y, Colorf& color)
{
	if (x < 0 || x >= width || y < 0 || y >= height)
		return;

	int index = y * pitch + x;
	Uint32 bedufColor = 0x00FF00FF;
	if (color.r > 0.f)
		bedufColor = 0xFFFFFFFF;
	pixels[index] = bedufColor;
}

void FrameBuffer::setPixel(int x, int y, Color& color)
{
	if (x < 0 || x >= width || y < 0 || y >= height)
		return;

	int index = y * pitch + x;
	pixels[index] = color.rgba.abgr;
}
