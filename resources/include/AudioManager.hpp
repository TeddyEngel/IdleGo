#ifndef AUDIO_MANAGER_HPP
#define AUDIO_MANAGER_HPP

#include "interfaces/IAudioManager.hpp"
#include "raylib.h"

class EventBus;

class AudioManager : public IAudioManager
{
public:
    explicit AudioManager(EventBus& eventBus);

    bool init() override;
    void deinit() override;
    void update() override;

    void playMusic() override;
    void stopMusic() override;
    void playCoinfx() const override;
    void playMiningHitfx() const override;

    void setMusicEnabled(bool enabled) override;
    bool isMusicEnabled() const override { return _musicEnabled; }
    void setSfxEnabled(bool enabled) override;
    bool isSfxEnabled() const override { return _sfxEnabled; }

    void reset() override;

private:
    Music _music;
    Sound _fxCoin;
    Sound _fxMiningHit;

    bool _musicEnabled = true;
    bool _sfxEnabled = true;

    EventBus& _eventBus;
};

#endif
