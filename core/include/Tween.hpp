#ifndef TWEEN_HPP
#define TWEEN_HPP

#include "EasingType.hpp"

#include <cstdint>
#include <functional>

using TweenId = uint32_t;

class Tween
{
public:
    using UpdateCallback = std::function<void(float value)>;
    using CompleteCallback = std::function<void()>;

    Tween(float startValue, float endValue, float duration, EasingType easing = EasingType::Linear);

    void setOnUpdate(UpdateCallback callback) { _onUpdate = callback; }
    void setOnComplete(CompleteCallback callback) { _onComplete = callback; }

    bool update(float deltaTime);
    bool isComplete() const { return _complete; }
    void cancel() { _complete = true; }

    float getValue() const { return _currentValue; }
    float getProgress() const { return _elapsed / _duration; }

private:
    float applyEasing(float t) const;

    float _startValue;
    float _endValue;
    float _duration;
    float _elapsed = 0.0f;
    float _currentValue;
    EasingType _easing;
    bool _complete = false;

    UpdateCallback _onUpdate;
    CompleteCallback _onComplete;
};

#endif
