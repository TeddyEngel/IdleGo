#include "Checkbox.hpp"

Checkbox::Checkbox(int x, int y, int size,
                   Color boxColor, Color checkColor, Color borderColor,
                   bool initialChecked)
    : _size(size)
    , _boxColor(boxColor)
    , _checkColor(checkColor)
    , _borderColor(borderColor)
    , _checked(initialChecked)
{
    setPosition(x, y);
}

void Checkbox::setChecked(bool checked)
{
    if (_checked != checked)
    {
        _checked = checked;
        checkedChanged.emit(_checked);
    }
}

void Checkbox::toggle()
{
    setChecked(!_checked);
}

Rectangle Checkbox::getAbsoluteBounds() const
{
    return { static_cast<float>(getAbsoluteX()), static_cast<float>(getAbsoluteY()),
             static_cast<float>(_size), static_cast<float>(_size) };
}

void Checkbox::onUpdate(float deltaTime)
{
    (void)deltaTime;

    if (!isEnabled())
        return;

    Rectangle bounds = getAbsoluteBounds();
    Vector2 mousePos = GetMousePosition();

    if (CheckCollisionPointRec(mousePos, bounds) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        toggle();
}

void Checkbox::onRender() const
{
    Rectangle bounds = getAbsoluteBounds();

    DrawRectangleRec(bounds, _boxColor);
    DrawRectangleLinesEx(bounds, static_cast<float>(kBorderThickness), _borderColor);

    if (_checked)
    {
        Rectangle checkRect = {
            bounds.x + kCheckPadding,
            bounds.y + kCheckPadding,
            bounds.width - 2 * kCheckPadding,
            bounds.height - 2 * kCheckPadding
        };
        DrawRectangleRec(checkRect, _checkColor);
    }
}
