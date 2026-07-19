#pragma once
#include <string>
#include <memory>
#include <cstdint>
#include <vector>
#include <filesystem>
#include "GLSL/glsl.hpp"
#include "color.hpp"

// enum class TextureType {
// 	Albedo,
// 	Normal,
// 	Roughness,
// 	Metalness,
// 	Emissive,
// 	Opacity,
// 	AmbientOcclusion,
// 	Height,
// 	Unknown
// };

// struct Bitmap {
// 	int width = 0;
// 	int height = 0;
// 	int channels = 4;

// 	std::vector<uint8_t> pixels;

// 	bool loadFromFile(const std::string& filePath);

// 	bool isValid() const
// 	{
// 		return width > 0 &&
// 			   height > 0 &&
// 			   channels == 4 &&
// 			   pixels.size() ==
// 				   static_cast<std::size_t>(width) *
// 				   static_cast<std::size_t>(height) * 4;
// 	}

// 	Color getPixel(int x, int y) const;
// };

typedef glsl::vec4 Colorf;

class Texture
{
public:
	Texture() = default;
	explicit Texture(const std::string& filePath);

	bool loadFromFile(const std::string& filePath);

	bool isValid() const
	{
		return width > 0 &&
			   height > 0 &&
			   channels == 4 &&
			   pixels.size() ==
				   static_cast<std::size_t>(width) *
				   static_cast<std::size_t>(height) * 4;
	}

	Color getPixel(int x, int y) const;
	Color sample8(const glsl::vec2& uv) const;
	Colorf sampleF(const glsl::vec2& uv) const; 

private:
	std::string path;

	int width = 0;
	int height = 0;
	int channels = 4;

	std::vector<uint8_t> pixels;
};
