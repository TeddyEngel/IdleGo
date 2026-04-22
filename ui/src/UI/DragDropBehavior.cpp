#include "UI/DragDropBehavior.hpp"

#include <cmath>

#include "InputState.hpp"

void DragDropBehavior::setCallbacks(DragStartCallback onDragStart, DragEndCallback onDragEnd)
{
    _onDragStart = onDragStart;
    _onDragEnd = onDragEnd;
}

void DragDropBehavior::update(Rectangle bounds, bool hasContent)
{
    _wasClickWithoutDrag = false;

    Vector2 mouse = GetMousePosition();
    bool isHovered = CheckCollisionPointRec(mouse, bounds);

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && isHovered && hasContent)
    {
        _isPressed = true;
        _dragStartPos = mouse;
    }

    if (_isPressed && IsMouseButtonDown(MOUSE_LEFT_BUTTON))
    {
        float distance = std::sqrt(
            (mouse.x - _dragStartPos.x) * (mouse.x - _dragStartPos.x) +
            (mouse.y - _dragStartPos.y) * (mouse.y - _dragStartPos.y)
        );

        if (!_isDragging && distance > _dragThreshold && hasContent)
        {
            _isDragging = true;
            InputState::setDragInProgress(true);
            if (_onDragStart)
                _onDragStart();
        }
    }

    if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON))
    {
        if (_isDragging)
        {
            if (_onDragEnd)
                _onDragEnd();
            _isDragging = false;
            InputState::setDragInProgress(false);
        }
        else if (_isPressed && isHovered)
            _wasClickWithoutDrag = true;

        _isPressed = false;
    }
}

void DragDropBehavior::reset()
{
    _isPressed = false;
    if (_isDragging)
        InputState::setDragInProgress(false);
    _isDragging = false;
    _wasClickWithoutDrag = false;
    _dragStartPos = {0, 0};
}
