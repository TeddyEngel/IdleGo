#include "NineSlice.hpp"

#include "interfaces/ITextureManager.hpp"

NineSlice::NineSlice(int x, int y, int width, int height,
                     ITextureManager& textureManager, const std::string& textureFilename,
                     int borderLeft, int borderRight, int borderTop, int borderBottom,
                     Color tint)
    : _width(width)
    , _height(height)
    , _borderLeft(borderLeft)
    , _borderRight(borderRight)
    , _borderTop(borderTop)
    , _borderBottom(borderBottom)
    , _tint(tint)
{
    setPosition(x, y);
    _texture = textureManager.getTexture(textureFilename);
}

NineSlice::NineSlice(int x, int y, int width, int height,
                     TextureHandle texture,
                     int borderLeft, int borderRight, int borderTop, int borderBottom,
                     Color tint)
    : _width(width)
    , _height(height)
    , _borderLeft(borderLeft)
    , _borderRight(borderRight)
    , _borderTop(borderTop)
    , _borderBottom(borderBottom)
    , _tint(tint)
    , _texture(texture)
{
    setPosition(x, y);
}

void NineSlice::setSize(int width, int height)
{
    _width = width;
    _height = height;
}

void NineSlice::onRender() const
{
    if (!_texture || !_texture->isValid())
        return;

    const Texture2D& tex = _texture->get();
    int texW = tex.width;
    int texH = tex.height;

    int absX = getAbsoluteX();
    int absY = getAbsoluteY();

    int srcCenterW = texW - _borderLeft - _borderRight;
    int srcCenterH = texH - _borderTop - _borderBottom;
    int dstCenterW = _width - _borderLeft - _borderRight;
    int dstCenterH = _height - _borderTop - _borderBottom;

    Rectangle srcRects[9] = {
        { 0, 0, static_cast<float>(_borderLeft), static_cast<float>(_borderTop) },
        { static_cast<float>(_borderLeft), 0, static_cast<float>(srcCenterW), static_cast<float>(_borderTop) },
        { static_cast<float>(texW - _borderRight), 0, static_cast<float>(_borderRight), static_cast<float>(_borderTop) },
        { 0, static_cast<float>(_borderTop), static_cast<float>(_borderLeft), static_cast<float>(srcCenterH) },
        { static_cast<float>(_borderLeft), static_cast<float>(_borderTop), static_cast<float>(srcCenterW), static_cast<float>(srcCenterH) },
        { static_cast<float>(texW - _borderRight), static_cast<float>(_borderTop), static_cast<float>(_borderRight), static_cast<float>(srcCenterH) },
        { 0, static_cast<float>(texH - _borderBottom), static_cast<float>(_borderLeft), static_cast<float>(_borderBottom) },
        { static_cast<float>(_borderLeft), static_cast<float>(texH - _borderBottom), static_cast<float>(srcCenterW), static_cast<float>(_borderBottom) },
        { static_cast<float>(texW - _borderRight), static_cast<float>(texH - _borderBottom), static_cast<float>(_borderRight), static_cast<float>(_borderBottom) },
    };

    Rectangle dstRects[9] = {
        { static_cast<float>(absX), static_cast<float>(absY), static_cast<float>(_borderLeft), static_cast<float>(_borderTop) },
        { static_cast<float>(absX + _borderLeft), static_cast<float>(absY), static_cast<float>(dstCenterW), static_cast<float>(_borderTop) },
        { static_cast<float>(absX + _width - _borderRight), static_cast<float>(absY), static_cast<float>(_borderRight), static_cast<float>(_borderTop) },
        { static_cast<float>(absX), static_cast<float>(absY + _borderTop), static_cast<float>(_borderLeft), static_cast<float>(dstCenterH) },
        { static_cast<float>(absX + _borderLeft), static_cast<float>(absY + _borderTop), static_cast<float>(dstCenterW), static_cast<float>(dstCenterH) },
        { static_cast<float>(absX + _width - _borderRight), static_cast<float>(absY + _borderTop), static_cast<float>(_borderRight), static_cast<float>(dstCenterH) },
        { static_cast<float>(absX), static_cast<float>(absY + _height - _borderBottom), static_cast<float>(_borderLeft), static_cast<float>(_borderBottom) },
        { static_cast<float>(absX + _borderLeft), static_cast<float>(absY + _height - _borderBottom), static_cast<float>(dstCenterW), static_cast<float>(_borderBottom) },
        { static_cast<float>(absX + _width - _borderRight), static_cast<float>(absY + _height - _borderBottom), static_cast<float>(_borderRight), static_cast<float>(_borderBottom) },
    };

    for (int i = 0; i < 9; i++)
        DrawTexturePro(tex, srcRects[i], dstRects[i], { 0, 0 }, 0.0f, _tint);
}
