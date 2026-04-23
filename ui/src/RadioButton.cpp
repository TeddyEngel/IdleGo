#include "RadioButton.hpp"

#include <algorithm>

RadioButton::RadioButton(int x, int y, int size,
                         Color circleColor, Color selectedColor, Color borderColor,
                         RadioButtonGroup& group, int value)
    : _size(size)
    , _circleColor(circleColor)
    , _selectedColor(selectedColor)
    , _borderColor(borderColor)
    , _group(group)
    , _value(value)
{
    setPosition(x, y);
    _group.registerButton(this);
}

void RadioButton::setSelected(bool isSelected)
{
    if (_selected != isSelected)
    {
        _selected = isSelected;
        if (_selected)
            selected.emit(_value);
    }
}

Rectangle RadioButton::getAbsoluteBounds() const
{
    return { static_cast<float>(getAbsoluteX()), static_cast<float>(getAbsoluteY()),
             static_cast<float>(_size), static_cast<float>(_size) };
}

void RadioButton::onUpdate(float deltaTime)
{
    (void)deltaTime;

    if (!isEnabled())
        return;

    Rectangle bounds = getAbsoluteBounds();
    Vector2 mousePos = GetMousePosition();

    if (CheckCollisionPointRec(mousePos, bounds) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        _group.selectButton(this);
}

void RadioButton::onRender() const
{
    Rectangle bounds = getAbsoluteBounds();
    float centerX = bounds.x + bounds.width / 2;
    float centerY = bounds.y + bounds.height / 2;
    float outerRadius = _size / 2.0f;
    float innerRadius = outerRadius * kInnerRadiusFactor;

    DrawCircle(static_cast<int>(centerX), static_cast<int>(centerY), outerRadius, _circleColor);
    DrawCircleLines(static_cast<int>(centerX), static_cast<int>(centerY), outerRadius, _borderColor);

    if (_selected)
        DrawCircle(static_cast<int>(centerX), static_cast<int>(centerY), innerRadius, _selectedColor);
}

void RadioButtonGroup::registerButton(RadioButton* button)
{
    _buttons.push_back(button);
}

void RadioButtonGroup::unregisterButton(RadioButton* button)
{
    _buttons.erase(std::remove(_buttons.begin(), _buttons.end(), button), _buttons.end());
    if (_selectedButton == button)
        _selectedButton = nullptr;
}

void RadioButtonGroup::selectButton(RadioButton* button)
{
    if (_selectedButton == button)
        return;

    if (_selectedButton)
        _selectedButton->setSelected(false);

    _selectedButton = button;
    if (_selectedButton)
    {
        _selectedButton->setSelected(true);
        selectionChanged.emit(_selectedButton->getValue());
    }
}

int RadioButtonGroup::getSelectedValue() const
{
    return _selectedButton ? _selectedButton->getValue() : -1;
}

void RadioButtonGroup::setSelectedValue(int value)
{
    for (RadioButton* button : _buttons)
    {
        if (button->getValue() == value)
        {
            selectButton(button);
            return;
        }
    }
}
