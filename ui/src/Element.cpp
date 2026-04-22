#include "Element.hpp"

#include "TweenSystem.hpp"

#include <cassert>

int Element::_nextCreationIndex = 0;

bool Element::init()
{
    if (_initialized)
        return true;

    _initialized = true;
    onInit();
    for (auto& child : _children)
    {
        assert(child && "Null child in _children during init");
        if (!child->_initialized)
            child->init();
    }
    return true;
}

void Element::deinit()
{
    if (!_initialized)
        return;

    for (auto it = _children.rbegin(); it != _children.rend(); ++it)
    {
        assert(*it && "Null child in _children during deinit");
        if ((*it)->_initialized)
            (*it)->deinit();
    }
    onDeinit();
    _initialized = false;
}

void Element::update(float deltaTime)
{
    if (!_enabled)
        return;

    _isUpdating = true;
    onUpdate(deltaTime);

    bool inputConsumed = false;
    for (auto it = _children.rbegin(); it != _children.rend(); ++it)
    {
        auto& child = *it;
        assert(child && "Null child in _children during input pass");
        if (!child->_enabled)
            continue;
        if (!inputConsumed && child->consumesInput())
            inputConsumed = true;
        else
            child->_inputConsumed = inputConsumed;
    }

    for (auto& child : _children)
    {
        assert(child && "Null child in _children during update");
        child->update(deltaTime);
    }

    for (auto& child : _children)
    {
        assert(child && "Null child in _children during input reset");
        child->_inputConsumed = false;
    }

    sortChildrenIfDirty();

    _isUpdating = false;
    flushPendingChildren();
    removeMarkedChildren();
}

void Element::render() const
{
    if (!_enabled)
        return;
    onRender();
    for (const auto& child : _children)
    {
        assert(child && "Null child in _children during render");
        child->render();
    }
    onPostRender();
}

void Element::sortChildrenIfDirty()
{
    if (!_childrenDirty)
        return;

    std::stable_sort(_children.begin(), _children.end(),
        [](const std::unique_ptr<Element>& a, const std::unique_ptr<Element>& b) {
            if (!a || !b)
                return false;
            if (a->_layer != b->_layer)
                return static_cast<int>(a->_layer) < static_cast<int>(b->_layer);
            if (a->_zOrder != b->_zOrder)
                return a->_zOrder < b->_zOrder;
            return a->_creationIndex < b->_creationIndex;
        });
    _childrenDirty = false;
}

void Element::clearChildren()
{
    for (auto it = _children.rbegin(); it != _children.rend(); ++it)
    {
        assert(*it && "Null child in _children during clearChildren");
        if ((*it)->_initialized)
            (*it)->deinit();
    }
    _children.clear();
    _childrenById.clear();
}

void Element::removeMarkedChildren()
{
    for (auto it = _children.begin(); it != _children.end();)
    {
        assert(*it && "Null child in _children during removeMarkedChildren");
        if ((*it)->_markedForRemoval)
        {
            if ((*it)->_initialized)
                (*it)->deinit();
            if (!(*it)->_id.empty())
                _childrenById.erase((*it)->_id);
            it = _children.erase(it);
        }
        else
            ++it;
    }
}

bool Element::removeChildById(const std::string& id)
{
    auto it = _childrenById.find(id);
    if (it == _childrenById.end())
        return false;

    it->second->markForRemoval();
    removeMarkedChildren();
    return true;
}

void Element::setLayer(RenderLayer layer)
{
    if (_layer == layer)
        return;
    _layer = layer;
    if (_parent)
        _parent->_childrenDirty = true;
}

void Element::setZOrder(int zOrder)
{
    if (_zOrder == zOrder)
        return;
    _zOrder = zOrder;
    if (_parent)
        _parent->_childrenDirty = true;
}

void Element::bringToFront()
{
    _creationIndex = _nextCreationIndex++;
    if (_parent)
        _parent->_childrenDirty = true;
}

void Element::flushPendingChildren()
{
    for (auto& child : _pendingChildren)
        _children.push_back(std::move(child));
    _pendingChildren.clear();
}

TweenId Element::animate(float startValue, float endValue, float duration,
                         Tween::UpdateCallback onUpdate,
                         Tween::CompleteCallback onComplete,
                         EasingType easing)
{
    return TweenSystem::instance().create(startValue, endValue, duration, onUpdate, onComplete, easing);
}

TweenId Element::animateX(int targetX, float duration, EasingType easing)
{
    return animate(static_cast<float>(_x), static_cast<float>(targetX), duration,
        [this](float value) { _x = static_cast<int>(value); },
        nullptr, easing);
}

TweenId Element::animateY(int targetY, float duration, EasingType easing)
{
    return animate(static_cast<float>(_y), static_cast<float>(targetY), duration,
        [this](float value) { _y = static_cast<int>(value); },
        nullptr, easing);
}

TweenId Element::animatePosition(int targetX, int targetY, float duration, EasingType easing)
{
    int startX = _x;
    int startY = _y;
    return animate(0.0f, 1.0f, duration,
        [this, startX, startY, targetX, targetY](float t) {
            _x = static_cast<int>(startX + (targetX - startX) * t);
            _y = static_cast<int>(startY + (targetY - startY) * t);
        },
        nullptr, easing);
}

void Element::cancelAnimation(TweenId id)
{
    TweenSystem::instance().cancel(id);
}

void Element::cancelAllAnimations()
{
    TweenSystem::instance().cancelAll();
}
