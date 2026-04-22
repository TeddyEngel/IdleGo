#ifndef PARTICLE_CONFIG_HPP
#define PARTICLE_CONFIG_HPP

#include "raylib.h"
#include "TextureResource.hpp"

enum class ParticleRenderMode
{
    Sprite,
    Rectangle,
    Circle
};

struct ParticleConfig
{
    ParticleRenderMode renderMode = ParticleRenderMode::Rectangle;
    TextureHandle texture = nullptr;
    Vector2 size = {4.0f, 4.0f};
    Color colorStart = WHITE;
    Color colorEnd = WHITE;
    float lifetimeMin = 0.5f;
    float lifetimeMax = 1.0f;
    float speedMin = 50.0f;
    float speedMax = 100.0f;
    float direction = -90.0f;
    float spreadAngle = 45.0f;
    float gravity = 200.0f;
    float rotationMin = 0.0f;
    float rotationMax = 360.0f;
    float angularVelocityMin = -180.0f;
    float angularVelocityMax = 180.0f;
    float scaleStart = 1.0f;
    float scaleEnd = 0.5f;
    bool additiveBlend = false;
    int count = 10;
};

#endif
