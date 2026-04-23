#ifndef SLIDER_HPP
#define SLIDER_HPP

#include "Element.hpp"
#include "Signal.hpp"
#include "raylib.h"

class Slider : public Element
{
public:
    enum class Orientation { Horizontal, Vertical };

    Slider(int x, int y, int width, int height,
           int minValue, int maxValue, int initialValue,
           Color trackColor, Color fillColor, Color handleColor,
           Orientation orientation = Orientation::Horizontal);

    int getValue() const;
    void setValue(int value);

    int getMinValue() const { return _minValue; }
    int getMaxValue() const { return _maxValue; }

    void setMinValue(int minValue);
    void setMaxValue(int maxValue);

    Signal<int> valueChanged;

protected:
    void onUpdate(float deltaTime) override;
    void onRender() const override;

private:
    float getValueProgress() const;
    int progressToValue(float progress) const;
    Rectangle getAbsoluteBounds() const;
    Rectangle getHandleBounds() const;

    int _width = 0;
    int _height = 0;
    int _minValue = 0;
    int _maxValue = 100;
    int _value = 0;

    Color _trackColor = {};
    Color _fillColor = {};
    Color _handleColor = {};

    Orientation _orientation = Orientation::Horizontal;
    bool _isDragging = false;

    static constexpr int kHandleSize = 16;
};

#endif
