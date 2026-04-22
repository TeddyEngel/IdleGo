#ifndef FONT_RESOURCE_HPP
#define FONT_RESOURCE_HPP

#include "raylib.h"

#include <memory>
#include <string>

class FontResource
{
public:
    explicit FontResource(const std::string& path, int fontSize = 32);
    explicit FontResource(const Font& font);
    ~FontResource();

    FontResource(const FontResource&) = delete;
    FontResource& operator=(const FontResource&) = delete;
    FontResource(FontResource&& other) noexcept;
    FontResource& operator=(FontResource&& other) noexcept;

    const Font& get() const { return _font; }
    bool isValid() const { return _font.texture.id != 0; }
    const std::string& getPath() const { return _path; }
    bool isOwned() const { return _owned; }

private:
    Font _font = {};
    std::string _path;
    bool _owned = true;
};

using FontHandle = std::shared_ptr<const FontResource>;

#endif
