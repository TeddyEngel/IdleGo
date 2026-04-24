#ifndef SCROLLVIEW_HPP
#define SCROLLVIEW_HPP

#include "Element.hpp"
#include "raylib.h"

class ScrollView : public Element
{
public:
    static constexpr float kScrollSpeed = 40.0f;

    ScrollView(int x, int y, int width, int height);

    void setContentHeight(int contentHeight);
    int getContentHeight() const { return _contentHeight; }
    int getViewportWidth() const { return _width; }
    int getViewportHeight() const { return _height; }

    float getScrollOffset() const { return _scrollOffset; }
    void setScrollOffset(float offset);
    void scrollToTop();
    void scrollToBottom();

    float getMaxScrollOffset() const;
    bool canScroll() const { return getMaxScrollOffset() > 0; }

    int getChildOffsetY() const override { return -static_cast<int>(_scrollOffset); }

protected:
    void onUpdate(float deltaTime) override;
    void onRender() const override;
    void onPostRender() const override;
    bool consumesInput() const override;

private:
    bool isMouseInViewport() const;
    Rectangle getViewportBounds() const;

    int _width;
    int _height;
    int _contentHeight;
    float _scrollOffset;

    bool _isDragging;
    bool _pressStartedInside;
    int _dragStartY;
    float _dragStartOffset;
};

#endif
