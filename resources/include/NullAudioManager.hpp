#ifndef NULL_AUDIO_MANAGER_HPP
#define NULL_AUDIO_MANAGER_HPP

#include "interfaces/IAudioManager.hpp"

class EventBus;

class NullAudioManager : public IAudioManager
{
public:
    explicit NullAudioManager(EventBus&) {}

    bool init() override { return true; }
    void deinit() override {}
    void update() override {}
    void playMusic() override {}
    void stopMusic() override {}
    void playCoinfx() const override {}
    void playMiningHitfx() const override {}

    void setMusicEnabled(bool enabled) override { _musicEnabled = enabled; }
    bool isMusicEnabled() const override { return _musicEnabled; }
    void setSfxEnabled(bool enabled) override { _sfxEnabled = enabled; }
    bool isSfxEnabled() const override { return _sfxEnabled; }

    void reset() override { _musicEnabled = true; _sfxEnabled = true; }

private:
    bool _musicEnabled = true;
    bool _sfxEnabled = true;
};

#endif
