#ifndef PANEL_HPP
#define PANEL_HPP

#include "Element.hpp"
#include "raylib.h"

class Panel : public Element
{
public:
    Panel(int x, int y, int width, int height, Color fillColor, Color borderColor, float opacity = 1.0f, bool showBorder = true);

    void setOpacity(float opacity) { _opacity = opacity; }
    float getOpacity() const { return _opacity; }
    void setSize(int width, int height) { _width = width; _height = height; }
    void setFillColor(Color fillColor) { _fillColor = fillColor; }
    void setBorderColor(Color borderColor) { _borderColor = borderColor; }
    void setShowBorder(bool showBorder) { _showBorder = showBorder; }
    bool showsBorder() const { return _showBorder; }

protected:
    void onRender() const override;

private:
    int _width;
    int _height;
    Color _fillColor;
    Color _borderColor;
    float _opacity;
    bool _showBorder;
};

#endif
