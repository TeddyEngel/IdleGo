#ifndef DRAG_DROP_BEHAVIOR_HPP
#define DRAG_DROP_BEHAVIOR_HPP

#include "raylib.h"

#include <functional>

class DragDropBehavior
{
public:
    using DragStartCallback = std::function<void()>;
    using DragEndCallback = std::function<void()>;

    void setCallbacks(DragStartCallback onDragStart, DragEndCallback onDragEnd);
    void setDragThreshold(float threshold) { _dragThreshold = threshold; }

    void update(Rectangle bounds, bool hasContent);

    bool isDragging() const { return _isDragging; }
    bool isPressed() const { return _isPressed; }
    bool wasClickWithoutDrag() const { return _wasClickWithoutDrag; }

    void reset();

private:
    DragStartCallback _onDragStart;
    DragEndCallback _onDragEnd;

    bool _isPressed = false;
    bool _isDragging = false;
    bool _wasClickWithoutDrag = false;
    Vector2 _dragStartPos = {0, 0};
    float _dragThreshold = 5.0f;
};

#endif
