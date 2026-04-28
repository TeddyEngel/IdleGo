#ifndef NULL_AUDIO_MANAGER_HPP
#define NULL_AUDIO_MANAGER_HPP

#include "IAudioManager.hpp"

#include <array>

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
    bool isMusicPlaying() const override { return false; }

    void playSound(const char*) const override {}

    bool loadSound(const char*, const char*, AudioChannel) override { return true; }
    bool loadMusic(const char*) override { return true; }

    void setChannelVolume(AudioChannel channel, float volume) override
    {
        _channelVolumes[static_cast<int>(channel)] = volume;
    }

    float getChannelVolume(AudioChannel channel) const override
    {
        return _channelVolumes[static_cast<int>(channel)];
    }

    void setChannelEnabled(AudioChannel channel, bool enabled) override
    {
        _channelEnabled[static_cast<int>(channel)] = enabled;
    }

    bool isChannelEnabled(AudioChannel channel) const override
    {
        return _channelEnabled[static_cast<int>(channel)];
    }

    void setMusicEnabled(bool enabled) override
    {
        _channelEnabled[static_cast<int>(AudioChannel::Music)] = enabled;
    }

    bool isMusicEnabled() const override
    {
        return _channelEnabled[static_cast<int>(AudioChannel::Music)];
    }

    void setSfxEnabled(bool enabled) override
    {
        _channelEnabled[static_cast<int>(AudioChannel::SFX)] = enabled;
    }

    bool isSfxEnabled() const override
    {
        return _channelEnabled[static_cast<int>(AudioChannel::SFX)];
    }

    void reset() override
    {
        _channelVolumes.fill(1.0f);
        _channelEnabled.fill(true);
    }

private:
    std::array<float, AUDIO_CHANNEL_COUNT> _channelVolumes = {1.0f, 1.0f, 1.0f, 1.0f};
    std::array<bool, AUDIO_CHANNEL_COUNT> _channelEnabled = {true, true, true, true};
};

#endif
