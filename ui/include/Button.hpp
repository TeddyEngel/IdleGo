#ifndef BUTTON_HPP
#define BUTTON_HPP

#include "Element.hpp"
#include "TextureResource.hpp"
#include "raylib.h"

#include <functional>
#include <string>

class ITextureManager;

class Button : public Element
{
public:
    enum class State { Normal, Hover, Pressed };
    using ClickCallback = std::function<void()>;

    Button();

    Button(int x, int y, int width, int height,
           Color normalColor, Color hoverColor, Color pressedColor,
           const std::string& text, Color textColor, int fontSize,
           int borderThickness, Color borderColor,
           ITextureManager& textureManager, const std::string& backgroundTextureFilename,
           ClickCallback onClicked,
           bool interactable = true,
           MouseCursor hoverCursor = MOUSE_CURSOR_POINTING_HAND);

    Button(int x, int y, int width, int height,
           Color normalColor, Color hoverColor, Color pressedColor,
           const std::string& text, Color textColor, int fontSize,
           int borderThickness, Color borderColor,
           TextureHandle backgroundTexture,
           ClickCallback onClicked,
           bool interactable = true,
           MouseCursor hoverCursor = MOUSE_CURSOR_POINTING_HAND);

    Button(int x, int y, int width, int height,
           Color normalColor, Color hoverColor, Color pressedColor,
           const std::string& text, Color textColor, int fontSize,
           int borderThickness, Color borderColor,
           ClickCallback onClicked,
           bool interactable = true,
           MouseCursor hoverCursor = MOUSE_CURSOR_POINTING_HAND);

    void setOnClick(ClickCallback callback) { _onClicked = std::move(callback); }
    void setText(const std::string& text) { _text = text; }
    void setInteractable(bool interactable) { _interactable = interactable; }
    bool isInteractable() const { return _interactable; }
    void setHoverCursor(MouseCursor cursor) { _hoverCursor = cursor; }

protected:
    void onUpdate(float deltaTime) override;
    void onRender() const override;

private:
    bool hasBackgroundTexture() const { return _backgroundTexture && _backgroundTexture->isValid(); }
    Rectangle getAbsoluteBounds() const;

    int _width = 0;
    int _height = 0;
    Color _normalColor = {};
    Color _hoverColor = {};
    Color _pressedColor = {};

    std::string _text;
    Color _textColor = {};
    int _fontSize = 0;

    int _borderThickness = 0;
    Color _borderColor = {};

    State _state = State::Normal;
    ClickCallback _onClicked;
    bool _interactable = true;
    MouseCursor _hoverCursor = MOUSE_CURSOR_POINTING_HAND;

    TextureHandle _backgroundTexture;
};

#endif
