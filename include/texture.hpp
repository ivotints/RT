#pragma once
#include <string>
#include <memory>
#include <cstdint>
#include <vector>
#include "GLSL/glsl.hpp"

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

struct Bitmap {
    int width = 0;
    int height = 0;
    int channels = 0;

    std::vector<uint8_t> pixels;

    bool loadFromFile(const std::string& filePath);

    bool isValid() const {
        return width > 0 && height > 0 && !pixels.empty();
    }
};

class Texture
{
public:
    Texture() = default;
    explicit Texture(const std::string& filePath);

    bool loadFromFile(const std::string& filePath);

    bool isValid() const
    {
        return bitmap && bitmap->isValid();
    }

private:
    std::string path;
    std::shared_ptr<Bitmap> bitmap;
};
