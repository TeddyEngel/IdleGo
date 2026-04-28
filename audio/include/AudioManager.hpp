#ifndef AUDIO_MANAGER_HPP
#define AUDIO_MANAGER_HPP

#include "IAudioManager.hpp"

#include "raylib.h"
#include <array>
#include <string>
#include <unordered_map>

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
    bool isMusicPlaying() const override;

    void playSound(const char* name) const override;

    bool loadSound(const char* name, const char* path, AudioChannel channel) override;
    bool loadMusic(const char* path) override;

    void setChannelVolume(AudioChannel channel, float volume) override;
    float getChannelVolume(AudioChannel channel) const override;

    void setChannelEnabled(AudioChannel channel, bool enabled) override;
    bool isChannelEnabled(AudioChannel channel) const override;

    void setMusicEnabled(bool enabled) override;
    bool isMusicEnabled() const override { return _channelEnabled[static_cast<int>(AudioChannel::Music)]; }
    void setSfxEnabled(bool enabled) override;
    bool isSfxEnabled() const override { return _channelEnabled[static_cast<int>(AudioChannel::SFX)]; }

    void reset() override;

private:
    float getEffectiveVolume(AudioChannel channel) const;
    void tryResumeMusicOnUserInteraction();

    struct SoundEntry
    {
        Sound sound;
        AudioChannel channel;
    };

    Music _music = {};
    std::unordered_map<std::string, SoundEntry> _sounds;

    std::array<float, AUDIO_CHANNEL_COUNT> _channelVolumes;
    std::array<bool, AUDIO_CHANNEL_COUNT> _channelEnabled;

    EventBus& _eventBus;
};

#endif
