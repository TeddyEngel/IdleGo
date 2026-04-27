#include "Label.hpp"

#include "TextUtils.hpp"

Label::Label(Font font, const std::string& text, Vector2 position, float fontSize, float spacing, Color color, bool strike)
    : _font(font)
    , _text(text)
    , _fontSize(fontSize)
    , _spacing(spacing)
    , _color(color)
    , _strike(strike)
{
    setPosition(static_cast<int>(position.x), static_cast<int>(position.y));
}

Label::Label(Font font, const std::string& text, int x, int y, float fontSize, float spacing, Color color, bool strike)
    : _font(font)
    , _text(text)
    , _fontSize(fontSize)
    , _spacing(spacing)
    , _color(color)
    , _strike(strike)
{
    setPosition(x, y);
}

void Label::setOutline(Color outlineColor, int outlineSize)
{
    _hasOutline = true;
    _outlineColor = outlineColor;
    _outlineSize = outlineSize;
}

void Label::clearOutline()
{
    _hasOutline = false;
}

void Label::setShadow(Color shadowColor, int shadowOffset)
{
    _hasShadow = true;
    _shadowColor = shadowColor;
    _shadowOffset = shadowOffset;
}

void Label::clearShadow()
{
    _hasShadow = false;
}

void Label::onRender() const
{
    Vector2 position = getAbsolutePosition();

    if (_strike)
        DrawStrikeEx(_font, _text.c_str(), position, _fontSize, _spacing, _color);
    else if (_hasOutline)
        DrawTextOutlineEx(_font, _text.c_str(), position, _fontSize, _spacing, _color, _outlineColor, _outlineSize);
    else if (_hasShadow)
        DrawTextShadowEx(_font, _text.c_str(), position, _fontSize, _spacing, _color, _shadowColor, _shadowOffset);
    else
        DrawTextEx(_font, _text.c_str(), position, _fontSize, _spacing, _color);
}

Vector2 Label::getAbsolutePosition() const
{
    return Vector2{ static_cast<float>(getAbsoluteX()), static_cast<float>(getAbsoluteY()) };
}
