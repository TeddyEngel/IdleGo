#ifndef I_AUDIO_MANAGER_HPP
#define I_AUDIO_MANAGER_HPP

class IAudioManager
{
public:
    virtual ~IAudioManager() = default;

    virtual bool init() = 0;
    virtual void deinit() = 0;
    virtual void update() = 0;
    virtual void playMusic() = 0;
    virtual void stopMusic() = 0;
    virtual void playCoinfx() const = 0;
    virtual void playMiningHitfx() const = 0;

    virtual void setMusicEnabled(bool enabled) = 0;
    virtual bool isMusicEnabled() const = 0;
    virtual void setSfxEnabled(bool enabled) = 0;
    virtual bool isSfxEnabled() const = 0;

    virtual void reset() = 0;
};

#endif
