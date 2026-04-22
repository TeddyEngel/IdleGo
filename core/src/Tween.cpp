#include "Tween.hpp"

#include "EasingUtils.hpp"

#include <algorithm>

Tween::Tween(float startValue, float endValue, float duration, EasingType easing)
    : _startValue(startValue)
    , _endValue(endValue)
    , _duration(duration)
    , _currentValue(startValue)
    , _easing(easing)
{
}

bool Tween::update(float deltaTime)
{
    if (_complete)
        return true;

    _elapsed += deltaTime;
    float t = std::clamp(_elapsed / _duration, 0.0f, 1.0f);
    float easedT = applyEasing(t);
    _currentValue = _startValue + (_endValue - _startValue) * easedT;

    if (_onUpdate)
        _onUpdate(_currentValue);

    if (_elapsed >= _duration)
    {
        _complete = true;
        _currentValue = _endValue;
        if (_onUpdate)
            _onUpdate(_currentValue);
        if (_onComplete)
            _onComplete();
    }

    return _complete;
}

float Tween::applyEasing(float t) const
{
    return EasingUtils::apply(_easing, t);
}
