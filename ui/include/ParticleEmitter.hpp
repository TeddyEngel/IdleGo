#ifndef PARTICLE_EMITTER_HPP
#define PARTICLE_EMITTER_HPP

#include "Element.hpp"
#include "Particle.hpp"
#include "ParticleConfig.hpp"

#include <vector>

class IRandomManager;

class ParticleEmitter : public Element
{
public:
    static constexpr int MAX_PARTICLES = 100;

    ParticleEmitter(IRandomManager& randomManager);

    void emit(float x, float y, const ParticleConfig& config);
    void emitRectangle(float x, float y, Color colorStart, Color colorEnd);
    void emitRectangleCritical(float x, float y, Color colorStart, Color colorEnd);
    void emitRectangleBurst(float x, float y, Color colorStart, Color colorEnd);
    bool hasActiveParticles() const;
    int getActiveParticleCount() const;

protected:
    void onUpdate(float deltaTime) override;
    void onRender() const override;

private:
    Particle* findInactiveParticle();
    void updateParticle(Particle& particle, float deltaTime);
    void renderParticle(const Particle& particle) const;
    Color lerpColor(Color start, Color end, float t) const;

    IRandomManager& _randomManager;
    std::vector<Particle> _particles;
};

#endif
