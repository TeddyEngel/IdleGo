#ifndef ELEMENT_HPP
#define ELEMENT_HPP

#include "interfaces/ILifecycle.hpp"
#include "interfaces/IRenderable.hpp"
#include "RenderLayer.hpp"
#include "Tween.hpp"

#include <algorithm>
#include <cassert>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

class Element : public ILifecycle, public IRenderable
{
public:
    virtual ~Element() = default;

    bool init() override;
    void deinit() override;
    void update(float deltaTime) override;
    void render() const override;

    template<typename T, typename... Args>
    T& addChild(const std::string& id, Args&&... args)
    {
        auto child = std::make_unique<T>(std::forward<Args>(args)...);
        child->_id = id;
        child->_parent = this;
        child->_creationIndex = _nextCreationIndex++;
        T& ref = *child;
        if (!id.empty())
            _childrenById[id] = child.get();
        if (_isUpdating)
            _pendingChildren.push_back(std::move(child));
        else
            _children.push_back(std::move(child));
        _childrenDirty = true;
        if (_initialized)
            ref.init();
        return ref;
    }

    template<typename T>
    T* getChild(const std::string& id)
    {
        auto it = _childrenById.find(id);
        if (it == _childrenById.end())
            return nullptr;
        return dynamic_cast<T*>(it->second);
    }

    template<typename T>
    const T* getChild(const std::string& id) const
    {
        auto it = _childrenById.find(id);
        if (it == _childrenById.end())
            return nullptr;
        return dynamic_cast<const T*>(it->second);
    }

    const std::string& getId() const { return _id; }
    Element* getParent() const { return _parent; }

    bool isInitialized() const { return _initialized; }
    bool isEnabled() const { return _enabled; }
    void setEnabled(bool enabled) { _enabled = enabled; }
    bool isMarkedForRemoval() const { return _markedForRemoval; }
    void markForRemoval() { _markedForRemoval = true; }
    void setInputBlocked(bool blocked) { _inputBlocked = blocked; }

    void clearChildren();
    void removeMarkedChildren();
    bool removeChildById(const std::string& id);
    const std::vector<std::unique_ptr<Element>>& getChildren() const { return _children; }

    void setLayer(RenderLayer layer);
    void setZOrder(int zOrder);
    void bringToFront();
    RenderLayer getLayer() const { return _layer; }
    int getZOrder() const { return _zOrder; }

    int getX() const { return _x; }
    int getY() const { return _y; }
    void setPosition(int x, int y) { _x = x; _y = y; }
    int getAbsoluteX() const { return _x + (_parent ? _parent->getAbsoluteX() + _parent->getChildOffsetX() : 0); }
    int getAbsoluteY() const { return _y + (_parent ? _parent->getAbsoluteY() + _parent->getChildOffsetY() : 0); }

    virtual int getChildOffsetX() const { return 0; }
    virtual int getChildOffsetY() const { return 0; }

    TweenId animate(float startValue, float endValue, float duration,
                    Tween::UpdateCallback onUpdate,
                    Tween::CompleteCallback onComplete = nullptr,
                    EasingType easing = EasingType::EaseOutQuad);

    TweenId animateX(int targetX, float duration, EasingType easing = EasingType::EaseOutQuad);
    TweenId animateY(int targetY, float duration, EasingType easing = EasingType::EaseOutQuad);
    TweenId animatePosition(int targetX, int targetY, float duration, EasingType easing = EasingType::EaseOutQuad);

    void cancelAnimation(TweenId id);
    void cancelAllAnimations();

protected:
    virtual void onInit() {}
    virtual void onDeinit() {}
    virtual void onUpdate(float deltaTime) { (void)deltaTime; }
    virtual void onRender() const {}
    virtual void onPostRender() const {}
    virtual bool consumesInput() const { return false; }

    virtual bool isInputConsumed() const { return _inputConsumed || _inputBlocked || (_parent && _parent->isInputConsumed()); }

    int _x = 0;
    int _y = 0;

private:
    void sortChildrenIfDirty();
    void flushPendingChildren();

    Element* _parent = nullptr;
    std::string _id;
    bool _initialized = false;
    bool _enabled = true;
    bool _inputConsumed = false;
    bool _inputBlocked = false;
    bool _markedForRemoval = false;
    bool _isUpdating = false;
    std::vector<std::unique_ptr<Element>> _children;
    std::vector<std::unique_ptr<Element>> _pendingChildren;
    std::unordered_map<std::string, Element*> _childrenById;

    RenderLayer _layer = RenderLayer::SceneUI;
    int _zOrder = 0;
    int _creationIndex = 0;
    mutable bool _childrenDirty = false;
    static int _nextCreationIndex;
};

#endif
