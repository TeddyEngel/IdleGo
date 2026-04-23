#include "TimeManager.hpp"

TimeManager& TimeManager::instance()
{
    static TimeManager instance;
    return instance;
}

void TimeManager::setTimeScale(float scale)
{
    if (scale < 0.0f)
        scale = 0.0f;

    _previousTimeScale = _timeScale;
    _timeScale = scale;
}

float TimeManager::getTimeScale() const
{
    return _timeScale;
}

float TimeManager::getScaledDeltaTime(float deltaTime) const
{
    return deltaTime * _timeScale;
}

float TimeManager::getUnscaledDeltaTime(float deltaTime) const
{
    return deltaTime;
}

bool TimeManager::isPaused() const
{
    return _timeScale == 0.0f;
}

void TimeManager::pause()
{
    if (_timeScale > 0.0f)
        _previousTimeScale = _timeScale;

    _timeScale = 0.0f;
}

void TimeManager::resume()
{
    if (_timeScale == 0.0f)
        _timeScale = _previousTimeScale > 0.0f ? _previousTimeScale : 1.0f;
}
