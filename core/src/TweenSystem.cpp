#include "TweenSystem.hpp"

TweenSystem& TweenSystem::instance()
{
    static TweenSystem instance;
    return instance;
}

bool TweenSystem::init()
{
    return true;
}

void TweenSystem::deinit()
{
    cancelAll();
}

void TweenSystem::update(float deltaTime)
{
    _toRemove.clear();

    for (auto& [id, tween] : _tweens)
    {
        if (tween->update(deltaTime))
            _toRemove.push_back(id);
    }

    for (TweenId id : _toRemove)
        _tweens.erase(id);
}

TweenId TweenSystem::create(float startValue, float endValue, float duration, EasingType easing)
{
    TweenId id = _nextId++;
    _tweens[id] = std::make_unique<Tween>(startValue, endValue, duration, easing);
    return id;
}

TweenId TweenSystem::create(float startValue, float endValue, float duration,
                             Tween::UpdateCallback onUpdate,
                             Tween::CompleteCallback onComplete,
                             EasingType easing)
{
    TweenId id = _nextId++;
    auto tween = std::make_unique<Tween>(startValue, endValue, duration, easing);
    tween->setOnUpdate(onUpdate);
    tween->setOnComplete(onComplete);
    _tweens[id] = std::move(tween);
    return id;
}

void TweenSystem::setOnUpdate(TweenId id, Tween::UpdateCallback callback)
{
    auto it = _tweens.find(id);
    if (it != _tweens.end())
        it->second->setOnUpdate(callback);
}

void TweenSystem::setOnComplete(TweenId id, Tween::CompleteCallback callback)
{
    auto it = _tweens.find(id);
    if (it != _tweens.end())
        it->second->setOnComplete(callback);
}

void TweenSystem::cancel(TweenId id)
{
    _tweens.erase(id);
}

void TweenSystem::cancelAll()
{
    _tweens.clear();
}

bool TweenSystem::isActive(TweenId id) const
{
    return _tweens.find(id) != _tweens.end();
}

Tween* TweenSystem::get(TweenId id)
{
    auto it = _tweens.find(id);
    return it != _tweens.end() ? it->second.get() : nullptr;
}
