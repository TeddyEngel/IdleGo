#ifndef EASING_UTILS_HPP
#define EASING_UTILS_HPP

#include "EasingType.hpp"

#include <cmath>

namespace EasingUtils
{

inline float linear(float t)
{
    return t;
}

inline float easeInQuad(float t)
{
    return t * t;
}

inline float easeOutQuad(float t)
{
    return t * (2.0f - t);
}

inline float easeInOutQuad(float t)
{
    return t < 0.5f ? 2.0f * t * t : -1.0f + (4.0f - 2.0f * t) * t;
}

inline float easeInCubic(float t)
{
    return t * t * t;
}

inline float easeOutCubic(float t)
{
    float f = t - 1.0f;
    return f * f * f + 1.0f;
}

inline float easeInOutCubic(float t)
{
    return t < 0.5f ? 4.0f * t * t * t : (t - 1.0f) * (2.0f * t - 2.0f) * (2.0f * t - 2.0f) + 1.0f;
}

inline float easeInExpo(float t)
{
    return t == 0.0f ? 0.0f : std::pow(2.0f, 10.0f * (t - 1.0f));
}

inline float easeOutExpo(float t)
{
    return t == 1.0f ? 1.0f : 1.0f - std::pow(2.0f, -10.0f * t);
}

inline float easeInOutExpo(float t)
{
    if (t == 0.0f) return 0.0f;
    if (t == 1.0f) return 1.0f;
    if (t < 0.5f) return 0.5f * std::pow(2.0f, 20.0f * t - 10.0f);
    return 1.0f - 0.5f * std::pow(2.0f, -20.0f * t + 10.0f);
}

inline float easeOutBack(float t)
{
    const float c1 = 1.70158f;
    const float c3 = c1 + 1.0f;
    return 1.0f + c3 * std::pow(t - 1.0f, 3.0f) + c1 * std::pow(t - 1.0f, 2.0f);
}

inline float easeOutElastic(float t)
{
    if (t == 0.0f) return 0.0f;
    if (t == 1.0f) return 1.0f;
    const float c4 = (2.0f * 3.14159265f) / 3.0f;
    return std::pow(2.0f, -10.0f * t) * std::sin((t * 10.0f - 0.75f) * c4) + 1.0f;
}

inline float easeOutBounce(float t)
{
    const float n1 = 7.5625f;
    const float d1 = 2.75f;

    if (t < 1.0f / d1)
        return n1 * t * t;
    else if (t < 2.0f / d1)
    {
        t -= 1.5f / d1;
        return n1 * t * t + 0.75f;
    }
    else if (t < 2.5f / d1)
    {
        t -= 2.25f / d1;
        return n1 * t * t + 0.9375f;
    }
    else
    {
        t -= 2.625f / d1;
        return n1 * t * t + 0.984375f;
    }
}

inline float apply(EasingType type, float t)
{
    switch (type)
    {
        case EasingType::Linear: return linear(t);
        case EasingType::EaseInQuad: return easeInQuad(t);
        case EasingType::EaseOutQuad: return easeOutQuad(t);
        case EasingType::EaseInOutQuad: return easeInOutQuad(t);
        case EasingType::EaseInCubic: return easeInCubic(t);
        case EasingType::EaseOutCubic: return easeOutCubic(t);
        case EasingType::EaseInOutCubic: return easeInOutCubic(t);
        case EasingType::EaseInExpo: return easeInExpo(t);
        case EasingType::EaseOutExpo: return easeOutExpo(t);
        case EasingType::EaseInOutExpo: return easeInOutExpo(t);
        case EasingType::EaseOutBack: return easeOutBack(t);
        case EasingType::EaseOutElastic: return easeOutElastic(t);
        case EasingType::EaseOutBounce: return easeOutBounce(t);
    }
    return t;
}

}

#endif
