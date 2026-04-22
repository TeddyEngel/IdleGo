#include "UI/ShakeEffect.hpp"

#include "interfaces/IRandomManager.hpp"

ShakeEffect::ShakeEffect(IRandomManager& randomManager)
    : _randomManager(randomManager)
{
}

void ShakeEffect::start(float duration, float intensity)
{
    _duration = duration;
    _timeRemaining = duration;
    _intensity = intensity;
}

void ShakeEffect::stop()
{
    _timeRemaining = 0.0f;
    _offset = {0.0f, 0.0f};
}

void ShakeEffect::update(float deltaTime)
{
    if (_timeRemaining <= 0.0f)
    {
        _offset = {0.0f, 0.0f};
        return;
    }

    _timeRemaining -= deltaTime;

    if (_timeRemaining <= 0.0f)
    {
        _timeRemaining = 0.0f;
        _offset = {0.0f, 0.0f};
        return;
    }

    float progress = _timeRemaining / _duration;
    float currentIntensity = _intensity * progress;

    _offset.x = _randomManager.getRandomValue(-currentIntensity, currentIntensity);
    _offset.y = _randomManager.getRandomValue(-currentIntensity, currentIntensity);
}

Vector2 ShakeEffect::getOffset() const
{
    return _offset;
}

bool ShakeEffect::isActive() const
{
    return _timeRemaining > 0.0f;
}
