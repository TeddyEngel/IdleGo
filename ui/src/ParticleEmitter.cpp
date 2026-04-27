#include "ParticleEmitter.hpp"

#include "interfaces/IRandomManager.hpp"
#include "RenderLayer.hpp"

#include <cmath>

ParticleEmitter::ParticleEmitter(IRandomManager& randomManager)
    : _randomManager(randomManager)
{
    _particles.resize(MAX_PARTICLES);
    setLayer(RenderLayer::Effects);
}

void ParticleEmitter::emit(float x, float y, const ParticleConfig& config)
{
    for (int i = 0; i < config.count; ++i)
    {
        Particle* particle = findInactiveParticle();
        if (!particle)
            break;

        particle->active = true;
        particle->age = 0.0f;
        particle->position = {x, y};

        float lifetime = _randomManager.getRandomValue(config.lifetimeMin, config.lifetimeMax);
        particle->lifetime = lifetime;

        float speed = _randomManager.getRandomValue(config.speedMin, config.speedMax);
        float halfSpread = config.spreadAngle / 2.0f;
        float angle = config.direction + _randomManager.getRandomValue(-halfSpread, halfSpread);
        float radians = angle * DEG2RAD;
        particle->velocity = {speed * cosf(radians), speed * sinf(radians)};

        particle->rotation = _randomManager.getRandomValue(config.rotationMin, config.rotationMax);
        particle->angularVelocity = _randomManager.getRandomValue(config.angularVelocityMin, config.angularVelocityMax);

        particle->scaleStart = config.scaleStart;
        particle->scaleEnd = config.scaleEnd;
        particle->scale = config.scaleStart;

        particle->colorStart = config.colorStart;
        particle->colorEnd = config.colorEnd;

        particle->gravity = config.gravity;
        particle->size = config.size;
        particle->texture = config.texture;
        particle->renderMode = config.renderMode;
        particle->additiveBlend = config.additiveBlend;
    }
}

void ParticleEmitter::emitRectangle(float x, float y, Color colorStart, Color colorEnd)
{
    ParticleConfig config;
    config.renderMode = ParticleRenderMode::Rectangle;
    config.size = {6.0f, 6.0f};
    config.colorStart = colorStart;
    config.colorEnd = colorEnd;
    config.lifetimeMin = 0.3f;
    config.lifetimeMax = 0.6f;
    config.speedMin = 80.0f;
    config.speedMax = 150.0f;
    config.direction = -90.0f;
    config.spreadAngle = 120.0f;
    config.gravity = 300.0f;
    config.scaleStart = 1.0f;
    config.scaleEnd = 0.3f;
    config.count = 8;
    emit(x, y, config);
}

void ParticleEmitter::emitRectangleCritical(float x, float y, Color colorStart, Color colorEnd)
{
    ParticleConfig config;
    config.renderMode = ParticleRenderMode::Rectangle;
    config.size = {7.0f, 7.0f};
    config.colorStart = colorStart;
    config.colorEnd = colorEnd;
    config.lifetimeMin = 0.35f;
    config.lifetimeMax = 0.7f;
    config.speedMin = 100.0f;
    config.speedMax = 200.0f;
    config.direction = -90.0f;
    config.spreadAngle = 180.0f;
    config.gravity = 350.0f;
    config.scaleStart = 1.1f;
    config.scaleEnd = 0.25f;
    config.count = 20;
    emit(x, y, config);
}

void ParticleEmitter::emitRectangleBurst(float x, float y, Color colorStart, Color colorEnd)
{
    ParticleConfig config;
    config.renderMode = ParticleRenderMode::Rectangle;
    config.size = {8.0f, 8.0f};
    config.colorStart = colorStart;
    config.colorEnd = colorEnd;
    config.lifetimeMin = 0.4f;
    config.lifetimeMax = 0.8f;
    config.speedMin = 150.0f;
    config.speedMax = 300.0f;
    config.direction = -90.0f;
    config.spreadAngle = 360.0f;
    config.gravity = 400.0f;
    config.scaleStart = 1.2f;
    config.scaleEnd = 0.2f;
    config.count = 30;
    emit(x, y, config);
}

bool ParticleEmitter::hasActiveParticles() const
{
    for (const Particle& particle : _particles)
    {
        if (particle.active)
            return true;
    }
    return false;
}

int ParticleEmitter::getActiveParticleCount() const
{
    int count = 0;
    for (const Particle& particle : _particles)
    {
        if (particle.active)
            ++count;
    }
    return count;
}

void ParticleEmitter::onUpdate(float deltaTime)
{
    for (Particle& particle : _particles)
    {
        if (particle.active)
            updateParticle(particle, deltaTime);
    }
}

void ParticleEmitter::onRender() const
{
    for (const Particle& particle : _particles)
    {
        if (particle.active)
            renderParticle(particle);
    }
}

Particle* ParticleEmitter::findInactiveParticle()
{
    for (Particle& particle : _particles)
    {
        if (!particle.active)
            return &particle;
    }
    return nullptr;
}

void ParticleEmitter::updateParticle(Particle& particle, float deltaTime)
{
    particle.age += deltaTime;

    if (particle.age >= particle.lifetime)
    {
        particle.active = false;
        return;
    }

    particle.velocity.y += particle.gravity * deltaTime;

    particle.position.x += particle.velocity.x * deltaTime;
    particle.position.y += particle.velocity.y * deltaTime;

    particle.rotation += particle.angularVelocity * deltaTime;

    float t = particle.age / particle.lifetime;
    particle.scale = particle.scaleStart + (particle.scaleEnd - particle.scaleStart) * t;
}

void ParticleEmitter::renderParticle(const Particle& particle) const
{
    float t = particle.age / particle.lifetime;
    Color color = lerpColor(particle.colorStart, particle.colorEnd, t);

    float alpha = 1.0f - t;
    color.a = static_cast<unsigned char>(color.a * alpha);

    if (particle.additiveBlend)
        BeginBlendMode(BLEND_ADDITIVE);

    float absoluteX = static_cast<float>(getAbsoluteX()) + particle.position.x;
    float absoluteY = static_cast<float>(getAbsoluteY()) + particle.position.y;

    switch (particle.renderMode)
    {
        case ParticleRenderMode::Sprite:
            if (particle.texture && particle.texture->isValid())
            {
                const Texture2D& texture = particle.texture->get();
                Rectangle source = {0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height)};
                float scaledWidth = particle.size.x * particle.scale;
                float scaledHeight = particle.size.y * particle.scale;
                Rectangle dest = {absoluteX, absoluteY, scaledWidth, scaledHeight};
                Vector2 origin = {scaledWidth / 2.0f, scaledHeight / 2.0f};
                DrawTexturePro(texture, source, dest, origin, particle.rotation, color);
            }
            break;

        case ParticleRenderMode::Rectangle:
        {
            float scaledWidth = particle.size.x * particle.scale;
            float scaledHeight = particle.size.y * particle.scale;
            Rectangle rect = {absoluteX - scaledWidth / 2.0f, absoluteY - scaledHeight / 2.0f, scaledWidth, scaledHeight};
            Vector2 origin = {scaledWidth / 2.0f, scaledHeight / 2.0f};
            DrawRectanglePro(rect, origin, particle.rotation, color);
            break;
        }

        case ParticleRenderMode::Circle:
        {
            float radius = (particle.size.x / 2.0f) * particle.scale;
            DrawCircleV({absoluteX, absoluteY}, radius, color);
            break;
        }
    }

    if (particle.additiveBlend)
        EndBlendMode();
}

Color ParticleEmitter::lerpColor(Color start, Color end, float t) const
{
    return {
        static_cast<unsigned char>(start.r + (end.r - start.r) * t),
        static_cast<unsigned char>(start.g + (end.g - start.g) * t),
        static_cast<unsigned char>(start.b + (end.b - start.b) * t),
        static_cast<unsigned char>(start.a + (end.a - start.a) * t)
    };
}
