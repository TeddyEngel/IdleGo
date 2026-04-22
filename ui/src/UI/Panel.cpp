#include "UI/Panel.hpp"

Panel::Panel(int x, int y, int width, int height, Color fillColor, Color borderColor, float opacity, bool showBorder)
    : _width(width)
    , _height(height)
    , _fillColor(fillColor)
    , _borderColor(borderColor)
    , _opacity(opacity)
    , _showBorder(showBorder)
{
    setPosition(x, y);
}

void Panel::onRender() const
{
    int absoluteX = getAbsoluteX();
    int absoluteY = getAbsoluteY();
    DrawRectangle(absoluteX, absoluteY, _width, _height, Fade(_fillColor, _opacity));
    if (_showBorder)
        DrawRectangleLines(absoluteX, absoluteY, _width, _height, _borderColor);
}
