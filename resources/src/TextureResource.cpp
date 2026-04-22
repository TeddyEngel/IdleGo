#include "TextureResource.hpp"

#include "Log.hpp"

TextureResource::TextureResource(const std::string& path)
    : _path(path)
{
    _texture = LoadTexture(path.c_str());
    if (!IsTextureValid(_texture))
        LOG_WARN("Failed to load texture: %s", path.c_str());
}

TextureResource::~TextureResource()
{
    if (IsTextureValid(_texture))
        UnloadTexture(_texture);
}

TextureResource::TextureResource(TextureResource&& other) noexcept
    : _texture(other._texture)
    , _path(std::move(other._path))
{
    other._texture = {};
}

TextureResource& TextureResource::operator=(TextureResource&& other) noexcept
{
    if (this != &other)
    {
        if (IsTextureValid(_texture))
            UnloadTexture(_texture);
        _texture = other._texture;
        _path = std::move(other._path);
        other._texture = {};
    }
    return *this;
}
