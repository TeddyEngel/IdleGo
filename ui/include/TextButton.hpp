#ifndef TEXT_BUTTON_HPP
#define TEXT_BUTTON_HPP

#include "Element.hpp"
#include "raylib.h"

#include <functional>
#include <string>

class TextButton : public Element
{
public:
    using ClickCallback = std::function<void()>;

    TextButton(Font font, const std::string& text, int x, int y, float fontSize, float spacing, Color color, ClickCallback onClick);

    void setText(const std::string& text);
    const std::string& getText() const { return _text; }
    int getWidth() const;
    int getHeight() const;

protected:
    void onUpdate(float deltaTime) override;
    void onRender() const override;

private:
    Rectangle getAbsoluteBounds() const;

    void invalidateTextSize();
    Vector2 getTextSize() const;

    Font _font;
    std::string _text;
    float _fontSize;
    float _spacing;
    Color _color;
    ClickCallback _onClick;
    bool _isHovered = false;
    mutable Vector2 _cachedTextSize = {0, 0};
    mutable bool _textSizeDirty = true;
};

#endif
