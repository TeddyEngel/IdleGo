#include "AudioManager.hpp"

#include "events/EventBus.hpp"
#include "events/MusicEnabledChangedEvent.hpp"
#include "events/SfxEnabledChangedEvent.hpp"
#include "Log.hpp"

AudioManager::AudioManager(EventBus& eventBus)
    : _eventBus(eventBus)
{
}

bool AudioManager::init()
{
    InitAudioDevice();

    if (!IsAudioDeviceReady())
    {
        LOG_ERROR("Failed to initialize audio device");
        return false;
    }

    _fxCoin = LoadSound("assets/audio/coin.wav");
    if (!IsSoundValid(_fxCoin))
    {
        LOG_ERROR("Failed to load sound: assets/audio/coin.wav");
        return false;
    }

    _fxMiningHit = LoadSound("assets/audio/sfx/mining-hit.wav");
    if (!IsSoundValid(_fxMiningHit))
    {
        LOG_ERROR("Failed to load sound: assets/audio/sfx/mining-hit.wav");
        return false;
    }

    _music = LoadMusicStream("assets/audio/music/soundtrack.wav");
    if (!IsMusicValid(_music))
    {
        LOG_ERROR("Failed to load music: assets/audio/music/soundtrack.wav");
        return false;
    }
    SetMusicVolume(_music, 1.0f);
    
    return true;
}

void AudioManager::deinit()
{
    if (IsMusicValid(_music))
        UnloadMusicStream(_music);
    if (IsSoundValid(_fxCoin))
        UnloadSound(_fxCoin);
    if (IsSoundValid(_fxMiningHit))
        UnloadSound(_fxMiningHit);

    CloseAudioDevice();
}

void AudioManager::update()
{
    UpdateMusicStream(_music);
}

void AudioManager::playMusic()
{
    if (_musicEnabled)
        PlayMusicStream(_music);
}

void AudioManager::stopMusic()
{
    StopMusicStream(_music);
}

void AudioManager::setMusicEnabled(bool enabled)
{
    _musicEnabled = enabled;
    if (_musicEnabled)
        PlayMusicStream(_music);
    else
        StopMusicStream(_music);

    _eventBus.emit(MusicEnabledChangedEvent{enabled});
}

void AudioManager::setSfxEnabled(bool enabled)
{
    _sfxEnabled = enabled;
    _eventBus.emit(SfxEnabledChangedEvent{enabled});
}

void AudioManager::playCoinfx() const
{
    if (_sfxEnabled)
        PlaySound(_fxCoin);
}

void AudioManager::playMiningHitfx() const
{
    if (_sfxEnabled)
        PlaySound(_fxMiningHit);
}

void AudioManager::reset()
{
    setMusicEnabled(true);
    setSfxEnabled(true);
}
