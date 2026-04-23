#ifndef RADIO_BUTTON_HPP
#define RADIO_BUTTON_HPP

#include "Element.hpp"
#include "Signal.hpp"
#include "raylib.h"

#include <string>

class RadioButtonGroup;

class RadioButton : public Element
{
public:
    RadioButton(int x, int y, int size,
                Color circleColor, Color selectedColor, Color borderColor,
                RadioButtonGroup& group, int value);

    bool isSelected() const { return _selected; }
    int getValue() const { return _value; }

    Signal<int> selected;

protected:
    void onUpdate(float deltaTime) override;
    void onRender() const override;

private:
    void setSelected(bool selected);
    Rectangle getAbsoluteBounds() const;

    int _size = 0;
    Color _circleColor = {};
    Color _selectedColor = {};
    Color _borderColor = {};
    RadioButtonGroup& _group;
    int _value = 0;
    bool _selected = false;

    static constexpr int kBorderThickness = 2;
    static constexpr float kInnerRadiusFactor = 0.5f;

    friend class RadioButtonGroup;
};

class RadioButtonGroup
{
public:
    void registerButton(RadioButton* button);
    void unregisterButton(RadioButton* button);
    void selectButton(RadioButton* button);

    int getSelectedValue() const;
    void setSelectedValue(int value);

    Signal<int> selectionChanged;

private:
    std::vector<RadioButton*> _buttons;
    RadioButton* _selectedButton = nullptr;
};

#endif
