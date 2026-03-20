#pragma once
#include <string>
#include <memory>
#include <cstdint>
#include "GLSL/glsl.hpp"

enum class TextureType {
	Albedo,
	Normal,
	Roughness,
	Metalness,
	Emissive,
	Opacity,
	AmbientOcclusion,
	Height,
	Unknown
};

class Texture {
public:
	Texture();
	Texture(const std::string& filePath, TextureType type);
	virtual ~Texture();

	// load from file
	bool loadFromFile(const std::string& filePath, TextureType type);

	// free memory
	void free();

	// getters
	inline int getWidth() const { return width; }
	inline int getHeight() const { return height; }
	inline int getChannels() const { return channels; }
	inline TextureType getType() const { return texType; }
	inline const std::string& getPath() const { return path; }
	inline const uint8_t* getData() const { return data.get(); }
	inline bool isValid() const { return data != nullptr; }

	// Заглушка sample: всегда возвращает белый цвет
	inline glsl::vec4 sample(const glsl::vec2&) const
	{
		return glsl::vec4(1.f); // RGB=1, A=1
	}

private:
	std::string path;
	TextureType texType = TextureType::Unknown;

	int width = 0;
	int height = 0;
	int channels = 0; // 1 = grayscale, 3 = RGB, 4 = RGBA

	// smart-pointer to raw image data
	std::unique_ptr<uint8_t[]> data;
};

