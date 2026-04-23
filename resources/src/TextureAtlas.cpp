#include "TextureAtlas.hpp"

#include <stdexcept>

TextureAtlas::TextureAtlas(TextureHandle texture)
    : _texture(std::move(texture))
{
}

void TextureAtlas::addRegion(const std::string& name, Rectangle region)
{
    _regions[name] = region;
}

void TextureAtlas::addRegion(const std::string& name, int x, int y, int width, int height)
{
    _regions[name] = Rectangle{
        static_cast<float>(x),
        static_cast<float>(y),
        static_cast<float>(width),
        static_cast<float>(height)
    };
}

void TextureAtlas::addGrid(const std::string& prefix, int columns, int rows, int cellWidth, int cellHeight, int startIndex)
{
    int index = startIndex;
    for (int row = 0; row < rows; ++row)
    {
        for (int col = 0; col < columns; ++col)
        {
            std::string name = prefix + std::to_string(index);
            addRegion(name, col * cellWidth, row * cellHeight, cellWidth, cellHeight);
            ++index;
        }
    }
}

bool TextureAtlas::hasRegion(const std::string& name) const
{
    return _regions.find(name) != _regions.end();
}

Rectangle TextureAtlas::getRegion(const std::string& name) const
{
    auto it = _regions.find(name);
    if (it == _regions.end())
        return Rectangle{0, 0, 0, 0};
    return it->second;
}

const Texture2D& TextureAtlas::getTexture() const
{
    static Texture2D empty = {};
    if (!_texture)
        return empty;
    return _texture->get();
}

void TextureAtlas::draw(const std::string& regionName, float x, float y, Color tint) const
{
    if (!isValid())
        return;

    Rectangle region = getRegion(regionName);
    if (region.width == 0 || region.height == 0)
        return;

    Rectangle dest = {x, y, region.width, region.height};
    DrawTexturePro(getTexture(), region, dest, {0, 0}, 0.0f, tint);
}

void TextureAtlas::drawScaled(const std::string& regionName, float x, float y, float scale, Color tint) const
{
    if (!isValid())
        return;

    Rectangle region = getRegion(regionName);
    if (region.width == 0 || region.height == 0)
        return;

    Rectangle dest = {x, y, region.width * scale, region.height * scale};
    DrawTexturePro(getTexture(), region, dest, {0, 0}, 0.0f, tint);
}

void TextureAtlas::drawEx(const std::string& regionName, Vector2 position, float rotation, float scale, Color tint) const
{
    if (!isValid())
        return;

    Rectangle region = getRegion(regionName);
    if (region.width == 0 || region.height == 0)
        return;

    Rectangle dest = {position.x, position.y, region.width * scale, region.height * scale};
    Vector2 origin = {region.width * scale * 0.5f, region.height * scale * 0.5f};
    DrawTexturePro(getTexture(), region, dest, origin, rotation, tint);
}
