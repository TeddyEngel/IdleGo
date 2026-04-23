#ifndef ANIMATION_FRAME_HPP
#define ANIMATION_FRAME_HPP

#include "raylib.h"
#include <string>

struct AnimationFrame
{
    std::string regionName;
    float duration = 0.1f;
};

#endif
