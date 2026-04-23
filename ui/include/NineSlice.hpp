#ifndef NINE_SLICE_HPP
#define NINE_SLICE_HPP

#include "Element.hpp"
#include "TextureResource.hpp"
#include "raylib.h"

class ITextureManager;

class NineSlice : public Element
{
public:
    NineSlice(int x, int y, int width, int height,
              ITextureManager& textureManager, const std::string& textureFilename,
              int borderLeft, int borderRight, int borderTop, int borderBottom,
              Color tint = WHITE);

    NineSlice(int x, int y, int width, int height,
              TextureHandle texture,
              int borderLeft, int borderRight, int borderTop, int borderBottom,
              Color tint = WHITE);

    void setSize(int width, int height);
    void setTint(Color tint) { _tint = tint; }

protected:
    void onRender() const override;

private:
    int _width = 0;
    int _height = 0;
    int _borderLeft = 0;
    int _borderRight = 0;
    int _borderTop = 0;
    int _borderBottom = 0;
    Color _tint = WHITE;
    TextureHandle _texture;
};

#endif
