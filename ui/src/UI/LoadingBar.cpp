#include "UI/LoadingBar.hpp"

#include <algorithm>
#include <cstdio>

LoadingBar::LoadingBar()
{
}

LoadingBar::LoadingBar(int x, int y, int width, int height,
                       Color backgroundColor, Color fillColor,
                       int borderThickness, Color borderColor,
                       DisplayMode displayMode, FontHandle font,
                       float fontSize, Color textColor)
    : _width(width)
    , _height(height)
    , _backgroundColor(backgroundColor)
    , _fillColor(fillColor)
    , _borderThickness(borderThickness)
    , _borderColor(borderColor)
    , _displayMode(displayMode)
    , _font(font)
    , _fontSize(fontSize)
    , _textColor(textColor)
{
    setPosition(x, y);
}

void LoadingBar::setProgress(float progress)
{
    _progress = std::clamp(progress, 0.0f, 1.0f);
}

void LoadingBar::setValues(const BigNumber& current, const BigNumber& max)
{
    _currentValue = current;
    _maxValue = max;
    if (max > BigNumber::Zero)
        setProgress(static_cast<float>((current / max).toDouble()));
    else
        setProgress(0.0f);
}

void LoadingBar::setValues(int current, int max)
{
    setValues(BigNumber(current), BigNumber(max));
}

void LoadingBar::onRender() const
{
    Rectangle bounds = getAbsoluteBounds();

    DrawRectangleRec(bounds, _backgroundColor);

    Rectangle fillRect = bounds;
    fillRect.width *= _progress;
    DrawRectangleRec(fillRect, _fillColor);

    if (_borderThickness > 0)
        DrawRectangleLinesEx(bounds, static_cast<float>(_borderThickness), _borderColor);

    if (_displayMode != DisplayMode::None && _font && _font->isValid())
        renderText();
}

void LoadingBar::renderText() const
{
    std::string text;

    switch (_displayMode)
    {
        case DisplayMode::Fraction:
            text = _currentValue.toStringWithSuffix() + " / " + _maxValue.toStringWithSuffix();
            break;

        case DisplayMode::Percentage:
            text = std::to_string(static_cast<int>(_progress * 100.0f)) + "%";
            break;

        case DisplayMode::Current:
            text = _currentValue.toStringWithSuffix();
            break;

        default:
            return;
    }

    const Font& font = _font->get();
    Vector2 textSize = MeasureTextEx(font, text.c_str(), _fontSize, 1);
    Rectangle bounds = getAbsoluteBounds();

    float textX = bounds.x + (bounds.width - textSize.x) / 2.0f;
    float textY = bounds.y + (bounds.height - textSize.y) / 2.0f;

    DrawTextEx(font, text.c_str(), Vector2{textX, textY}, _fontSize, 1, _textColor);
}

Rectangle LoadingBar::getAbsoluteBounds() const
{
    return Rectangle{
        static_cast<float>(getAbsoluteX()),
        static_cast<float>(getAbsoluteY()),
        static_cast<float>(_width),
        static_cast<float>(_height)
    };
}
