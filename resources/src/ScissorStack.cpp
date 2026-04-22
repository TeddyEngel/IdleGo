#include "ScissorStack.hpp"

#include <algorithm>

std::vector<Rectangle> ScissorStack::_stack;

void ScissorStack::push(Rectangle rect)
{
    if (!_stack.empty())
        rect = intersect(_stack.back(), rect);

    _stack.push_back(rect);
    BeginScissorMode(
        static_cast<int>(rect.x),
        static_cast<int>(rect.y),
        static_cast<int>(rect.width),
        static_cast<int>(rect.height)
    );
}

void ScissorStack::pop()
{
    if (_stack.empty())
        return;

    _stack.pop_back();
    EndScissorMode();

    if (!_stack.empty())
    {
        const Rectangle& prev = _stack.back();
        BeginScissorMode(
            static_cast<int>(prev.x),
            static_cast<int>(prev.y),
            static_cast<int>(prev.width),
            static_cast<int>(prev.height)
        );
    }
}

bool ScissorStack::isEmpty()
{
    return _stack.empty();
}

Rectangle ScissorStack::intersect(const Rectangle& a, const Rectangle& b)
{
    float x1 = std::max(a.x, b.x);
    float y1 = std::max(a.y, b.y);
    float x2 = std::min(a.x + a.width, b.x + b.width);
    float y2 = std::min(a.y + a.height, b.y + b.height);

    float width = std::max(0.0f, x2 - x1);
    float height = std::max(0.0f, y2 - y1);

    return {x1, y1, width, height};
}
