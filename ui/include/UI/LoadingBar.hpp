#ifndef LOADING_BAR_HPP
#define LOADING_BAR_HPP

#include "BigNumber.hpp"
#include "Element.hpp"
#include "FontResource.hpp"
#include "raylib.h"

class LoadingBar : public Element
{
public:
    enum class DisplayMode
    {
        None,
        Fraction,
        Percentage,
        Current
    };

    LoadingBar();
    LoadingBar(int x, int y, int width, int height,
               Color backgroundColor, Color fillColor,
               int borderThickness = 0, Color borderColor = BLACK,
               DisplayMode displayMode = DisplayMode::None,
               FontHandle font = nullptr, float fontSize = 16.0f,
               Color textColor = WHITE);

    void setProgress(float progress);
    float getProgress() const { return _progress; }

    void setValues(const BigNumber& current, const BigNumber& max);
    void setValues(int current, int max);
    void setDisplayMode(DisplayMode mode) { _displayMode = mode; }

protected:
    void onRender() const override;

private:
    Rectangle getAbsoluteBounds() const;
    void renderText() const;

    int _width = 0;
    int _height = 0;
    Color _backgroundColor = GRAY;
    Color _fillColor = GREEN;
    int _borderThickness = 0;
    Color _borderColor = BLACK;
    float _progress = 0.0f;

    DisplayMode _displayMode = DisplayMode::None;
    FontHandle _font;
    float _fontSize = 16.0f;
    Color _textColor = WHITE;
    BigNumber _currentValue;
    BigNumber _maxValue;
};

#endif
