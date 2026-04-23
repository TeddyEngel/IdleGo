#ifndef TEXTURE_ATLAS_HPP
#define TEXTURE_ATLAS_HPP

#include "TextureResource.hpp"

#include "raylib.h"
#include <string>
#include <unordered_map>

class TextureAtlas
{
public:
    explicit TextureAtlas(TextureHandle texture);

    void addRegion(const std::string& name, Rectangle region);
    void addRegion(const std::string& name, int x, int y, int width, int height);
    void addGrid(const std::string& prefix, int columns, int rows, int cellWidth, int cellHeight, int startIndex = 0);

    bool hasRegion(const std::string& name) const;
    Rectangle getRegion(const std::string& name) const;

    const Texture2D& getTexture() const;
    TextureHandle getTextureHandle() const { return _texture; }
    bool isValid() const { return _texture && _texture->isValid(); }

    void draw(const std::string& regionName, float x, float y, Color tint = WHITE) const;
    void drawScaled(const std::string& regionName, float x, float y, float scale, Color tint = WHITE) const;
    void drawEx(const std::string& regionName, Vector2 position, float rotation, float scale, Color tint = WHITE) const;

private:
    TextureHandle _texture;
    std::unordered_map<std::string, Rectangle> _regions;
};

#endif
