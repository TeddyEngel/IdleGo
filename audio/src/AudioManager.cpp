#include "AudioManager.hpp"

#include "events/EventBus.hpp"
#include "events/MusicEnabledChangedEvent.hpp"
#include "events/SfxEnabledChangedEvent.hpp"
#include "Log.hpp"

AudioManager::AudioManager(EventBus& eventBus)
    : _eventBus(eventBus)
{
    _channelVolumes.fill(1.0f);
    _channelEnabled.fill(true);
}

bool AudioManager::init()
{
    InitAudioDevice();

    if (!IsAudioDeviceReady())
    {
        LOG_ERROR("Failed to initialize audio device");
        return false;
    }

    return true;
}

void AudioManager::deinit()
{
    if (IsMusicValid(_music))
        UnloadMusicStream(_music);

    for (auto& [name, entry] : _sounds)
    {
        if (IsSoundValid(entry.sound))
            UnloadSound(entry.sound);
    }
    _sounds.clear();

    CloseAudioDevice();
}

void AudioManager::update()
{
    if (!IsMusicValid(_music))
        return;

    UpdateMusicStream(_music);

    #if defined(PLATFORM_WEB)
        tryResumeMusicOnUserInteraction();
    #endif
}

void AudioManager::tryResumeMusicOnUserInteraction()
{
    // Web browsers block audio until user interaction - check for mouse input to unblock
    bool musicEnabled = _channelEnabled[static_cast<int>(AudioChannel::Music)];
    
    if (musicEnabled && !IsMusicStreamPlaying(_music) && IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        PlayMusicStream(_music);
}

void AudioManager::playMusic()
{
    if (_channelEnabled[static_cast<int>(AudioChannel::Music)] && IsMusicValid(_music))
        PlayMusicStream(_music);
}

void AudioManager::stopMusic()
{
    if (IsMusicValid(_music))
        StopMusicStream(_music);
}

bool AudioManager::isMusicPlaying() const
{
    return IsMusicValid(_music) && IsMusicStreamPlaying(_music);
}

void AudioManager::playSound(const char* name) const
{
    auto it = _sounds.find(name);
    if (it == _sounds.end())
    {
        LOG_WARN("Sound not found: %s", name);
        return;
    }

    const auto& entry = it->second;
    if (_channelEnabled[static_cast<int>(entry.channel)])
    {
        SetSoundVolume(entry.sound, getEffectiveVolume(entry.channel));
        PlaySound(entry.sound);
    }
}

void AudioManager::setChannelVolume(AudioChannel channel, float volume)
{
    _channelVolumes[static_cast<int>(channel)] = volume;

    if (channel == AudioChannel::Music && IsMusicValid(_music))
        SetMusicVolume(_music, getEffectiveVolume(AudioChannel::Music));
}

float AudioManager::getChannelVolume(AudioChannel channel) const
{
    return _channelVolumes[static_cast<int>(channel)];
}

void AudioManager::setChannelEnabled(AudioChannel channel, bool enabled)
{
    _channelEnabled[static_cast<int>(channel)] = enabled;

    if (channel == AudioChannel::Music)
    {
        if (IsMusicValid(_music))
        {
            if (enabled)
                PlayMusicStream(_music);
            else
                StopMusicStream(_music);
        }
        _eventBus.emit(MusicEnabledChangedEvent{enabled});
    }
    else if (channel == AudioChannel::SFX)
        _eventBus.emit(SfxEnabledChangedEvent{enabled});
}

bool AudioManager::isChannelEnabled(AudioChannel channel) const
{
    return _channelEnabled[static_cast<int>(channel)];
}

void AudioManager::setMusicEnabled(bool enabled)
{
    setChannelEnabled(AudioChannel::Music, enabled);
}

void AudioManager::setSfxEnabled(bool enabled)
{
    setChannelEnabled(AudioChannel::SFX, enabled);
}

void AudioManager::reset()
{
    _channelVolumes.fill(1.0f);
    _channelEnabled.fill(true);

    if (IsMusicValid(_music))
        SetMusicVolume(_music, 1.0f);
}

bool AudioManager::loadSound(const char* name, const char* path, AudioChannel channel)
{
    Sound sound = LoadSound(path);
    if (!IsSoundValid(sound))
    {
        LOG_ERROR("Failed to load sound: %s", path);
        return false;
    }

    _sounds[name] = SoundEntry{sound, channel};
    return true;
}

bool AudioManager::loadMusic(const char* path)
{
    if (IsMusicValid(_music))
        UnloadMusicStream(_music);

    _music = LoadMusicStream(path);
    if (!IsMusicValid(_music))
    {
        LOG_ERROR("Failed to load music: %s", path);
        return false;
    }
    SetMusicVolume(_music, getEffectiveVolume(AudioChannel::Music));

    if (_channelEnabled[static_cast<int>(AudioChannel::Music)])
        PlayMusicStream(_music);

    return true;
}

float AudioManager::getEffectiveVolume(AudioChannel channel) const
{
    return _channelVolumes[static_cast<int>(channel)];
}
