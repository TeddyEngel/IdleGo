#include "UI/ImageView.hpp"

#include "interfaces/ITextureManager.hpp"

ImageView::ImageView(int x, int y, int width, int height, TextureHandle texture)
    : _width(width)
    , _height(height)
    , _texture(texture)
{
    setPosition(x, y);
}

ImageView::ImageView(int x, int y, int width, int height, ITextureManager& textureManager, const std::string& filename)
    : _width(width)
    , _height(height)
{
    setPosition(x, y);
    if (!filename.empty())
        _texture = textureManager.getTexture(filename);
}

void ImageView::setTexture(TextureHandle texture)
{
    _texture = texture;
}

void ImageView::onRender() const
{
    int x = getAbsoluteX();
    int y = getAbsoluteY();

    if (_showBorder)
    {
        DrawRectangleLines(x - 5, y - 5, _width + 10, _height + 10, _borderColor);
        DrawRectangleLines(x - 4, y - 4, _width + 8, _height + 8, _backgroundColor);
        DrawRectangleLines(x - 3, y - 3, _width + 6, _height + 6, _borderColor);
    }

    DrawRectangle(x, y, _width, _height, _backgroundColor);

    if (!_texture || !_texture->isValid())
        return;

    const Texture2D& texture = _texture->get();
    Rectangle source = { 0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height) };
    Rectangle dest = { static_cast<float>(x), static_cast<float>(y), static_cast<float>(_width), static_cast<float>(_height) };
    DrawTexturePro(texture, source, dest, { 0, 0 }, 0.0f, WHITE);
}
