#ifndef AUDIO_CHANNEL_HPP
#define AUDIO_CHANNEL_HPP

enum class AudioChannel
{
    Music,
    SFX,
    UI,
    Ambient
};

constexpr int AUDIO_CHANNEL_COUNT = 4;

#endif
