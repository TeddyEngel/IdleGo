#include "Slider.hpp"

Slider::Slider(int x, int y, int width, int height,
               int minValue, int maxValue, int initialValue,
               Color trackColor, Color fillColor, Color handleColor,
               Orientation orientation)
    : _width(width)
    , _height(height)
    , _minValue(minValue)
    , _maxValue(maxValue)
    , _value(initialValue)
    , _trackColor(trackColor)
    , _fillColor(fillColor)
    , _handleColor(handleColor)
    , _orientation(orientation)
{
    setPosition(x, y);
    if (_value < _minValue)
        _value = _minValue;
    if (_value > _maxValue)
        _value = _maxValue;
}

int Slider::getValue() const
{
    return _value;
}

void Slider::setValue(int value)
{
    if (value < _minValue)
        value = _minValue;
    if (value > _maxValue)
        value = _maxValue;

    if (_value != value)
    {
        _value = value;
        valueChanged.emit(_value);
    }
}

void Slider::setMinValue(int minValue)
{
    _minValue = minValue;
    if (_value < _minValue)
        setValue(_minValue);
}

void Slider::setMaxValue(int maxValue)
{
    _maxValue = maxValue;
    if (_value > _maxValue)
        setValue(_maxValue);
}

float Slider::getValueProgress() const
{
    if (_maxValue == _minValue)
        return 0.0f;

    return static_cast<float>(_value - _minValue) / static_cast<float>(_maxValue - _minValue);
}

int Slider::progressToValue(float progress) const
{
    if (progress < 0.0f)
        progress = 0.0f;
    if (progress > 1.0f)
        progress = 1.0f;

    return _minValue + static_cast<int>(progress * (_maxValue - _minValue) + 0.5f);
}

Rectangle Slider::getAbsoluteBounds() const
{
    return { static_cast<float>(getAbsoluteX()), static_cast<float>(getAbsoluteY()),
             static_cast<float>(_width), static_cast<float>(_height) };
}

Rectangle Slider::getHandleBounds() const
{
    int absX = getAbsoluteX();
    int absY = getAbsoluteY();
    float progress = getValueProgress();

    if (_orientation == Orientation::Horizontal)
    {
        float handleX = static_cast<float>(absX) + progress * (_width - kHandleSize);
        return { handleX, static_cast<float>(absY), static_cast<float>(kHandleSize), static_cast<float>(_height) };
    }
    else
    {
        float handleY = static_cast<float>(absY) + (1.0f - progress) * (_height - kHandleSize);
        return { static_cast<float>(absX), handleY, static_cast<float>(_width), static_cast<float>(kHandleSize) };
    }
}

void Slider::onUpdate(float deltaTime)
{
    (void)deltaTime;

    if (!isEnabled())
        return;

    Rectangle bounds = getAbsoluteBounds();
    Vector2 mousePos = GetMousePosition();
    bool isMouseOver = CheckCollisionPointRec(mousePos, bounds);

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && isMouseOver)
        _isDragging = true;

    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
        _isDragging = false;

    if (_isDragging)
    {
        float progress;
        if (_orientation == Orientation::Horizontal)
        {
            float relX = mousePos.x - bounds.x;
            progress = relX / _width;
        }
        else
        {
            float relY = mousePos.y - bounds.y;
            progress = 1.0f - (relY / _height);
        }

        int newValue = progressToValue(progress);
        setValue(newValue);
    }
}

void Slider::onRender() const
{
    Rectangle bounds = getAbsoluteBounds();

    DrawRectangleRec(bounds, _trackColor);

    float progress = getValueProgress();
    if (_orientation == Orientation::Horizontal)
    {
        Rectangle fillRect = { bounds.x, bounds.y, bounds.width * progress, bounds.height };
        DrawRectangleRec(fillRect, _fillColor);
    }
    else
    {
        float fillHeight = bounds.height * progress;
        Rectangle fillRect = { bounds.x, bounds.y + bounds.height - fillHeight, bounds.width, fillHeight };
        DrawRectangleRec(fillRect, _fillColor);
    }

    Rectangle handleBounds = getHandleBounds();
    DrawRectangleRec(handleBounds, _handleColor);
}
