#include <SDL3_image/SDL_image.h>
#include <algorithm>
#include "texture.hpp"

// #include <cstring>

// bool Bitmap::loadFromFile(const std::string& filePath)
// {
// 	SDL_Surface* loaded = IMG_Load(filePath.c_str());

// 	if (!loaded)
// 	{
// 		SDL_Log(
// 			"Failed to load image '%s': %s",
// 			filePath.c_str(),
// 			SDL_GetError()
// 		);

// 		return false;
// 	}

// 	SDL_Surface* converted = SDL_ConvertSurface(
// 		loaded,
// 		SDL_PIXELFORMAT_RGBA32
// 	);

// 	SDL_DestroySurface(loaded);

// 	if (!converted)
// 	{
// 		SDL_Log(
// 			"Failed to convert image '%s': %s",
// 			filePath.c_str(),
// 			SDL_GetError()
// 		);

// 		return false;
// 	}

// 	width = converted->w;
// 	height = converted->h;
// 	channels = 4;

// 	pixels.resize(static_cast<size_t>(width) * height * channels);

// 	const auto* src = static_cast<const uint8_t*>(converted->pixels);

// 	for (int y = 0; y < height; ++y)
// 	{
// 		const uint8_t* srcRow =
// 			src + static_cast<size_t>(y) * converted->pitch;

// 		uint8_t* dstRow =
// 			pixels.data() +
// 			static_cast<size_t>(y) * width * channels;

// 		std::memcpy(dstRow, srcRow,
// 					static_cast<size_t>(width) * channels);
// 	}

// 	SDL_DestroySurface(converted);

// 	return true;
// }

// Color Bitmap::getPixel(int x, int y) const
// {
// 	if (!isValid())
// 		return {255, 255, 255, 255};

// 	x = std::clamp(x, 0, width - 1);
// 	y = std::clamp(y, 0, height - 1);

// 	const std::size_t index =
// 		(static_cast<std::size_t>(y) * width + x) * 4;

// 	return {
// 		pixels[index + 0],
// 		pixels[index + 1],
// 		pixels[index + 2],
// 		pixels[index + 3]
// 	};
// }

// Texture::Texture() {}

Texture::Texture(const std::string& filePath)
{
	loadFromFile(filePath);
}

// Texture::~Texture() {}

bool Texture::loadFromFile(const std::string& filePath)
{
	SDL_Surface* loaded = IMG_Load(filePath.c_str());

	if (!loaded)
		return false;

	SDL_Surface* converted =
		SDL_ConvertSurface(loaded, SDL_PIXELFORMAT_RGBA32);

	SDL_DestroySurface(loaded);

	if (!converted)
		return false;

	width = converted->w;
	height = converted->h;
	channels = 4;

	pixels.resize(
		static_cast<std::size_t>(width) *
		static_cast<std::size_t>(height) * 4
	);

	const auto* src =
		static_cast<const uint8_t*>(converted->pixels);

	for (int y = 0; y < height; ++y)
	{
		const uint8_t* srcRow =
			src + static_cast<std::size_t>(y) * converted->pitch;

		uint8_t* dstRow =
			pixels.data() +
			static_cast<std::size_t>(y) *
			static_cast<std::size_t>(width) * 4;

		std::memcpy(
			dstRow,
			srcRow,
			static_cast<std::size_t>(width) * 4
		);
	}

	SDL_DestroySurface(converted);

	path = filePath;

	return true;
}

Color Texture::getPixel(int x, int y) const
{
	if (!isValid())
		return {255, 255, 255, 255};

	x = std::clamp(x, 0, width - 1);
	y = std::clamp(y, 0, height - 1);

	const std::size_t index =
		(static_cast<std::size_t>(y) *
		 static_cast<std::size_t>(width) +
		 static_cast<std::size_t>(x)) * 4;

	return {
		pixels[index + 0],
		pixels[index + 1],
		pixels[index + 2],
		pixels[index + 3]
	};
}

Color Texture::sample8(const glsl::vec2& uv) const
{
	if (!isValid())
		return {255, 255, 255, 255};

	// Repeat
	float u = uv.x - std::floor(uv.x);
	float v = uv.y - std::floor(uv.y);

	// OBJ -> image coordinates
	v = 1.0f - v;

	const int x = std::clamp(
		static_cast<int>(u * width),
		0,
		width - 1);

	const int y = std::clamp(
		static_cast<int>(v * height),
		0,
		height - 1);

	return getPixel(x, y);
}

Colorf Texture::sampleF(const glsl::vec2& uv) const
{
	const Color c = sample8(uv);

	constexpr float inv255 = 1.0f / 255.0f;

	return {
		c.rgba.r * inv255,
		c.rgba.g * inv255,
		c.rgba.b * inv255,
		c.rgba.a * inv255
	};
}
