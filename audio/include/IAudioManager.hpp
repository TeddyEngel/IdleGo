#ifndef I_AUDIO_MANAGER_HPP
#define I_AUDIO_MANAGER_HPP

#include "AudioChannel.hpp"

class IAudioManager
{
public:
    virtual ~IAudioManager() = default;

    virtual bool init() = 0;
    virtual void deinit() = 0;
    virtual void update() = 0;

    virtual void playMusic() = 0;
    virtual void stopMusic() = 0;
    virtual bool isMusicPlaying() const = 0;

    virtual void playSound(const char* name) const = 0;

    virtual bool loadSound(const char* name, const char* path, AudioChannel channel) = 0;
    virtual bool loadMusic(const char* path) = 0;

    virtual void setChannelVolume(AudioChannel channel, float volume) = 0;
    virtual float getChannelVolume(AudioChannel channel) const = 0;

    virtual void setChannelEnabled(AudioChannel channel, bool enabled) = 0;
    virtual bool isChannelEnabled(AudioChannel channel) const = 0;

    virtual void setMusicEnabled(bool enabled) = 0;
    virtual bool isMusicEnabled() const = 0;
    virtual void setSfxEnabled(bool enabled) = 0;
    virtual bool isSfxEnabled() const = 0;

    virtual void reset() = 0;
};

#endif
