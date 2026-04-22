#ifndef SHAKE_EFFECT_HPP
#define SHAKE_EFFECT_HPP

#include "raylib.h"

class IRandomManager;

class ShakeEffect
{
public:
    ShakeEffect(IRandomManager& randomManager);

    void start(float duration, float intensity);
    void stop();
    void update(float deltaTime);

    Vector2 getOffset() const;
    bool isActive() const;

private:
    IRandomManager& _randomManager;
    float _duration = 0.0f;
    float _timeRemaining = 0.0f;
    float _intensity = 0.0f;
    Vector2 _offset = {0.0f, 0.0f};
};

#endif
