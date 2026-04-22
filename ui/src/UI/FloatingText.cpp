#include "UI/FloatingText.hpp"

FloatingText::FloatingText(Font font, const std::string& text, int x, int y, float fontSize, float spacing, Color color, Vector2 direction, float speed, float duration)
    : _font(font)
    , _text(text)
    , _fontSize(fontSize)
    , _spacing(spacing)
    , _color(color)
    , _direction(direction)
    , _speed(speed)
    , _duration(duration)
{
    setPosition(x, y);
}

void FloatingText::onUpdate(float deltaTime)
{
    _elapsed += deltaTime;

    if (_elapsed >= _duration)
    {
        markForRemoval();
        return;
    }

    _offsetX += _direction.x * _speed * deltaTime;
    _offsetY += _direction.y * _speed * deltaTime;
}

void FloatingText::onRender() const
{
    float alpha = 1.0f - (_elapsed / _duration);

    Vector2 position = {
        static_cast<float>(getAbsoluteX()) + _offsetX,
        static_cast<float>(getAbsoluteY()) + _offsetY
    };

    Color color = {
        _color.r,
        _color.g,
        _color.b,
        static_cast<unsigned char>(255 * alpha)
    };

    DrawTextEx(_font, _text.c_str(), position, _fontSize, _spacing, color);
}
