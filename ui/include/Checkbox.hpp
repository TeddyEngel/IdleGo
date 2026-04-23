#ifndef CHECKBOX_HPP
#define CHECKBOX_HPP

#include "Element.hpp"
#include "Signal.hpp"
#include "raylib.h"

class Checkbox : public Element
{
public:
    Checkbox(int x, int y, int size,
             Color boxColor, Color checkColor, Color borderColor,
             bool initialChecked = false);

    bool isChecked() const { return _checked; }
    void setChecked(bool checked);
    void toggle();

    Signal<bool> checkedChanged;

protected:
    void onUpdate(float deltaTime) override;
    void onRender() const override;

private:
    Rectangle getAbsoluteBounds() const;

    int _size = 0;
    Color _boxColor = {};
    Color _checkColor = {};
    Color _borderColor = {};
    bool _checked = false;

    static constexpr int kBorderThickness = 2;
    static constexpr int kCheckPadding = 4;
};

#endif
