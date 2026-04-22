#ifndef IMAGE_VIEW_HPP
#define IMAGE_VIEW_HPP

#include "Element.hpp"
#include "TextureResource.hpp"
#include "raylib.h"

#include <string>

class ITextureManager;

class ImageView : public Element
{
public:
    ImageView(int x, int y, int width, int height, TextureHandle texture);
    ImageView(int x, int y, int width, int height, ITextureManager& textureManager, const std::string& filename);

    void setTexture(TextureHandle texture);
    void setShowBorder(bool showBorder) { _showBorder = showBorder; }
    void setBackgroundColor(Color color) { _backgroundColor = color; }
    void setBorderColor(Color color) { _borderColor = color; }

    int getWidth() const { return _width; }
    int getHeight() const { return _height; }

protected:
    void onRender() const override;

private:
    int _width;
    int _height;
    TextureHandle _texture;
    bool _showBorder = false;
    Color _backgroundColor = LIGHTGRAY;
    Color _borderColor = DARKGRAY;
};

#endif
