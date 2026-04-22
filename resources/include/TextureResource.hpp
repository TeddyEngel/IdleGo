#ifndef TEXTURE_RESOURCE_HPP
#define TEXTURE_RESOURCE_HPP

#include "raylib.h"

#include <memory>
#include <string>

class TextureResource
{
public:
    explicit TextureResource(const std::string& path);
    ~TextureResource();

    TextureResource(const TextureResource&) = delete;
    TextureResource& operator=(const TextureResource&) = delete;
    TextureResource(TextureResource&& other) noexcept;
    TextureResource& operator=(TextureResource&& other) noexcept;

    const Texture2D& get() const { return _texture; }
    bool isValid() const { return _texture.id != 0; }
    const std::string& getPath() const { return _path; }

private:
    Texture2D _texture = {};
    std::string _path;
};

using TextureHandle = std::shared_ptr<const TextureResource>;

#endif
