#include "UI/Button.hpp"

#include "InputState.hpp"
#include "interfaces/ITextureManager.hpp"

Button::Button()
{
}

Button::Button(int x, int y, int width, int height,
               Color normalColor, Color hoverColor, Color pressedColor,
               const std::string& text, Color textColor, int fontSize,
               int borderThickness, Color borderColor,
               ITextureManager& textureManager, const std::string& backgroundTextureFilename,
               ClickCallback onClicked,
               bool interactable,
               MouseCursor hoverCursor)
    : _width(width)
    , _height(height)
    , _normalColor(normalColor)
    , _hoverColor(hoverColor)
    , _pressedColor(pressedColor)
    , _text(text)
    , _textColor(textColor)
    , _fontSize(fontSize)
    , _borderThickness(borderThickness)
    , _borderColor(borderColor)
    , _onClicked(onClicked)
    , _interactable(interactable)
    , _hoverCursor(hoverCursor)
{
    setPosition(x, y);
    if (!backgroundTextureFilename.empty())
        _backgroundTexture = textureManager.getTexture(backgroundTextureFilename);
}

Button::Button(int x, int y, int width, int height,
               Color normalColor, Color hoverColor, Color pressedColor,
               const std::string& text, Color textColor, int fontSize,
               int borderThickness, Color borderColor,
               TextureHandle backgroundTexture,
               ClickCallback onClicked,
               bool interactable,
               MouseCursor hoverCursor)
    : _width(width)
    , _height(height)
    , _normalColor(normalColor)
    , _hoverColor(hoverColor)
    , _pressedColor(pressedColor)
    , _text(text)
    , _textColor(textColor)
    , _fontSize(fontSize)
    , _borderThickness(borderThickness)
    , _borderColor(borderColor)
    , _backgroundTexture(backgroundTexture)
    , _onClicked(onClicked)
    , _interactable(interactable)
    , _hoverCursor(hoverCursor)
{
    setPosition(x, y);
}

Button::Button(int x, int y, int width, int height,
               Color normalColor, Color hoverColor, Color pressedColor,
               const std::string& text, Color textColor, int fontSize,
               int borderThickness, Color borderColor,
               ClickCallback onClicked,
               bool interactable,
               MouseCursor hoverCursor)
    : _width(width)
    , _height(height)
    , _normalColor(normalColor)
    , _hoverColor(hoverColor)
    , _pressedColor(pressedColor)
    , _text(text)
    , _textColor(textColor)
    , _fontSize(fontSize)
    , _borderThickness(borderThickness)
    , _borderColor(borderColor)
    , _onClicked(onClicked)
    , _interactable(interactable)
    , _hoverCursor(hoverCursor)
{
    setPosition(x, y);
}

void Button::onUpdate(float deltaTime)
{
    (void)deltaTime;

    if (!_interactable || isInputConsumed() || isMarkedForRemoval())
    {
        _state = State::Normal;
        return;
    }

    Vector2 mouse = GetMousePosition();
    Rectangle bounds = getAbsoluteBounds();

    if (!CheckCollisionPointRec(mouse, bounds))
    {
        _state = State::Normal;
        return;
    }

    SetMouseCursor(_hoverCursor);

    if (IsMouseButtonDown(MOUSE_LEFT_BUTTON))
        _state = State::Pressed;
    else
        _state = State::Hover;

    if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON) && !InputState::isDragInProgress())
    {
        if (_onClicked)
            _onClicked();
    }
}

void Button::onRender() const
{
    Color fill;
    if (_interactable)
    {
        switch (_state)
        {
            case State::Normal:  fill = _normalColor;  break;
            case State::Hover:   fill = _hoverColor;   break;
            case State::Pressed: fill = _pressedColor; break;
        }
    }
    else
        fill = ColorBrightness(_normalColor, -0.4f);

    Rectangle bounds = getAbsoluteBounds();

    if (hasBackgroundTexture())
    {
        const Texture2D& texture = _backgroundTexture->get();
        Rectangle source = { 0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height) };
        DrawTexturePro(texture, source, bounds, { 0, 0 }, 0.0f, fill);
    }
    else
        DrawRectangleRec(bounds, fill);

    if (_borderThickness > 0)
        DrawRectangleLinesEx(bounds, static_cast<float>(_borderThickness), _borderColor);

    int size = (_fontSize > 0) ? _fontSize : 20;
    int textWidth = MeasureText(_text.c_str(), size);

    float tx = bounds.x + bounds.width * 0.5f - static_cast<float>(textWidth) * 0.5f;
    float ty = bounds.y + bounds.height * 0.5f - static_cast<float>(size) * 0.5f;

    DrawText(_text.c_str(), static_cast<int>(tx), static_cast<int>(ty), size, _textColor);
}

Rectangle Button::getAbsoluteBounds() const
{
    return Rectangle{
        static_cast<float>(getAbsoluteX()),
        static_cast<float>(getAbsoluteY()),
        static_cast<float>(_width),
        static_cast<float>(_height)
    };
}
