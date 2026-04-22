#ifndef PARTICLE_HPP
#define PARTICLE_HPP

#include "raylib.h"
#include "UI/ParticleConfig.hpp"

struct Particle
{
    Vector2 position = {0.0f, 0.0f};
    Vector2 velocity = {0.0f, 0.0f};
    float rotation = 0.0f;
    float angularVelocity = 0.0f;
    float scale = 1.0f;
    float scaleStart = 1.0f;
    float scaleEnd = 0.5f;
    float lifetime = 1.0f;
    float age = 0.0f;
    Color colorStart = WHITE;
    Color colorEnd = WHITE;
    float gravity = 0.0f;
    Vector2 size = {4.0f, 4.0f};
    TextureHandle texture = nullptr;
    ParticleRenderMode renderMode = ParticleRenderMode::Rectangle;
    bool additiveBlend = false;
    bool active = false;
};

#endif
