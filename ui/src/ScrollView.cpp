#include "ScrollView.hpp"

#include <algorithm>

#include "ScissorStack.hpp"

ScrollView::ScrollView(int x, int y, int width, int height)
    : _width(width)
    , _height(height)
    , _contentHeight(height)
    , _scrollOffset(0.0f)
    , _isDragging(false)
    , _pressStartedInside(false)
    , _dragStartY(0)
    , _dragStartOffset(0.0f)
{
    setPosition(x, y);
}

void ScrollView::setContentHeight(int contentHeight)
{
    _contentHeight = contentHeight;
    setScrollOffset(_scrollOffset);
}

void ScrollView::setScrollOffset(float offset)
{
    float maxOffset = getMaxScrollOffset();
    _scrollOffset = std::clamp(offset, 0.0f, maxOffset);
}

void ScrollView::scrollToTop()
{
    setScrollOffset(0.0f);
}

void ScrollView::scrollToBottom()
{
    setScrollOffset(getMaxScrollOffset());
}

float ScrollView::getMaxScrollOffset() const
{
    int overflow = _contentHeight - _height;
    return overflow > 0 ? static_cast<float>(overflow) : 0.0f;
}

bool ScrollView::isMouseInViewport() const
{
    Vector2 mousePosition = GetMousePosition();
    Rectangle bounds = getViewportBounds();
    return CheckCollisionPointRec(mousePosition, bounds);
}

Rectangle ScrollView::getViewportBounds() const
{
    return {
        static_cast<float>(getAbsoluteX()),
        static_cast<float>(getAbsoluteY()),
        static_cast<float>(_width),
        static_cast<float>(_height)
    };
}

void ScrollView::onUpdate(float deltaTime)
{
    (void)deltaTime;

    bool mouseInViewport = isMouseInViewport();

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        _pressStartedInside = mouseInViewport && !isInputConsumed();
    }

    if (isInputConsumed() || !_pressStartedInside)
    {
        _isDragging = false;
        if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT))
            _pressStartedInside = false;
        return;
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && mouseInViewport && canScroll())
    {
        _isDragging = true;
        _dragStartY = GetMouseY();
        _dragStartOffset = _scrollOffset;
    }

    if (_isDragging)
    {
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            int currentY = GetMouseY();
            int deltaY = _dragStartY - currentY;
            setScrollOffset(_dragStartOffset + static_cast<float>(deltaY));
        }
        else
        {
            _isDragging = false;
            _pressStartedInside = false;
        }
    }

    if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        _pressStartedInside = false;

    float wheel = GetMouseWheelMove();
    if (wheel != 0.0f && mouseInViewport && canScroll())
        setScrollOffset(_scrollOffset - wheel * kScrollSpeed);
}

void ScrollView::onRender() const
{
    ScissorStack::push(getViewportBounds());
}

void ScrollView::onPostRender() const
{
    ScissorStack::pop();
}

bool ScrollView::consumesInput() const
{
    return _isDragging || _pressStartedInside;
}
