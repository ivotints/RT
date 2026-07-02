#include "texture.hpp"

// Texture::Texture() {}

Texture::Texture(const std::string& filePath)
{
    loadFromFile(filePath);
}

// Texture::~Texture() {}

bool Texture::loadFromFile(const std::string& filePath)
{
    auto bmp = std::make_shared<Bitmap>();

    if (!bmp->loadFromFile(filePath))
        return false;

    path = filePath;
    bitmap = std::move(bmp);

    return true;
}
