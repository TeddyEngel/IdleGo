#include "Timer.hpp"

Timer::Timer(float totalSeconds)
{
    init(totalSeconds);
}

void Timer::init(float totalSeconds)
{
    _totalSeconds = totalSeconds;
    _secondsRemaining = totalSeconds;
}

void Timer::reset()
{
    _secondsRemaining = _totalSeconds;
}

void Timer::update(float deltaTime)
{
    _secondsRemaining -= deltaTime;
    if (_secondsRemaining < 0.0f)
        _secondsRemaining = 0.0f;
}

float Timer::getSecondsRemaining() const
{
    return _secondsRemaining;
}

float Timer::getProgress() const
{
    if (_totalSeconds <= 0.0f)
        return 0.0f;
    return 1.0f - (_secondsRemaining / _totalSeconds);
}

bool Timer::isComplete() const
{
    return _secondsRemaining <= 0.0f;
}

float Timer::getElapsed() const
{
    return _totalSeconds - _secondsRemaining;
}

void Timer::setElapsed(float elapsed)
{
    _secondsRemaining = _totalSeconds - elapsed;
    if (_secondsRemaining < 0.0f)
        _secondsRemaining = 0.0f;
}
