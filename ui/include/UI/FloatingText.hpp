#ifndef FLOATING_TEXT_HPP
#define FLOATING_TEXT_HPP

#include "Element.hpp"
#include "raylib.h"

#include <string>

class FloatingText : public Element
{
public:
    FloatingText(Font font, const std::string& text, int x, int y, float fontSize, float spacing, Color color, Vector2 direction, float speed, float duration);

protected:
    void onUpdate(float deltaTime) override;
    void onRender() const override;

private:
    Font _font;
    std::string _text;
    float _fontSize;
    float _spacing;
    Color _color;
    Vector2 _direction;
    float _speed;
    float _duration;
    float _elapsed = 0.0f;
    float _offsetX = 0.0f;
    float _offsetY = 0.0f;
};

#endif
