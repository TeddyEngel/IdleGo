#include "FontResource.hpp"

FontResource::FontResource(const std::string& path, int fontSize)
    : _path(path)
    , _owned(true)
{
    bool isBitmapFont = path.ends_with(".png") || path.ends_with(".bmp");
    if (isBitmapFont)
        _font = LoadFont(path.c_str());
    else
        _font = LoadFontEx(path.c_str(), fontSize, nullptr, 0);
}

FontResource::FontResource(const Font& font)
    : _font(font)
    , _owned(false)
{
}

FontResource::~FontResource()
{
    if (_owned && isValid())
        UnloadFont(_font);
}

FontResource::FontResource(FontResource&& other) noexcept
    : _font(other._font)
    , _path(std::move(other._path))
    , _owned(other._owned)
{
    other._font = {};
    other._owned = false;
}

FontResource& FontResource::operator=(FontResource&& other) noexcept
{
    if (this != &other)
    {
        if (_owned && isValid())
            UnloadFont(_font);

        _font = other._font;
        _path = std::move(other._path);
        _owned = other._owned;

        other._font = {};
        other._owned = false;
    }
    return *this;
}
