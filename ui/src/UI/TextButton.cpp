#include "UI/TextButton.hpp"

#include "InputState.hpp"

TextButton::TextButton(Font font, const std::string& text, int x, int y, float fontSize, float spacing, Color color, ClickCallback onClick)
    : _font(font)
    , _text(text)
    , _fontSize(fontSize)
    , _spacing(spacing)
    , _color(color)
    , _onClick(onClick)
{
    setPosition(x, y);
}

void TextButton::setText(const std::string& text)
{
    if (_text != text)
    {
        _text = text;
        invalidateTextSize();
    }
}

void TextButton::invalidateTextSize()
{
    _textSizeDirty = true;
}

Vector2 TextButton::getTextSize() const
{
    if (_textSizeDirty)
    {
        _cachedTextSize = MeasureTextEx(_font, _text.c_str(), _fontSize, _spacing);
        _textSizeDirty = false;
    }
    return _cachedTextSize;
}

int TextButton::getWidth() const
{
    return static_cast<int>(getTextSize().x);
}

int TextButton::getHeight() const
{
    return static_cast<int>(getTextSize().y);
}

void TextButton::onUpdate(float deltaTime)
{
    (void)deltaTime;

    if (isInputConsumed())
    {
        _isHovered = false;
        return;
    }

    Vector2 mouse = GetMousePosition();
    Rectangle bounds = getAbsoluteBounds();

    _isHovered = CheckCollisionPointRec(mouse, bounds);

    if (_isHovered)
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);

    if (_isHovered && IsMouseButtonReleased(MOUSE_LEFT_BUTTON) && !InputState::isDragInProgress())
    {
        if (_onClick)
            _onClick();
    }
}

void TextButton::onRender() const
{
    Vector2 position = { static_cast<float>(getAbsoluteX()), static_cast<float>(getAbsoluteY()) };
    DrawTextEx(_font, _text.c_str(), position, _fontSize, _spacing, _color);

    if (_isHovered)
    {
        Vector2 size = getTextSize();
        float underlineY = position.y + size.y;
        DrawLineEx({ position.x, underlineY }, { position.x + size.x, underlineY }, 2.0f, _color);
    }
}

Rectangle TextButton::getAbsoluteBounds() const
{
    Vector2 size = getTextSize();
    return Rectangle{
        static_cast<float>(getAbsoluteX()),
        static_cast<float>(getAbsoluteY()),
        size.x,
        size.y
    };
}
