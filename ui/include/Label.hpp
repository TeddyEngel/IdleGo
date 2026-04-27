#ifndef LABEL_HPP
#define LABEL_HPP

#include "Element.hpp"
#include "raylib.h"

#include <string>

class Label : public Element
{
public:
    Label(Font font, const std::string& text, Vector2 position, float fontSize, float spacing, Color color, bool strike = false);
    Label(Font font, const std::string& text, int x, int y, float fontSize, float spacing, Color color, bool strike = false);

    void setText(const std::string& text) { _text = text; }
    const std::string& getText() const { return _text; }
    void setColor(Color color) { _color = color; }
    void setFont(Font font) { _font = font; }
    void setSpacing(float spacing) { _spacing = spacing; }
    void setStrike(bool strike) { _strike = strike; }
    void setOutline(Color outlineColor, int outlineSize = 1);
    void clearOutline();
    void setShadow(Color shadowColor, int shadowOffset = 1);
    void clearShadow();

protected:
    void onRender() const override;

private:
    Vector2 getAbsolutePosition() const;

    Font _font;
    std::string _text;
    float _fontSize;
    float _spacing;
    Color _color;
    bool _strike;
    bool _hasOutline = false;
    Color _outlineColor = BLACK;
    int _outlineSize = 1;
    bool _hasShadow = false;
    Color _shadowColor = BLACK;
    int _shadowOffset = 1;
};

#endif
