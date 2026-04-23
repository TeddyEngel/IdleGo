#ifndef ANIMATION_HPP
#define ANIMATION_HPP

#include "AnimationFrame.hpp"
#include "TextureAtlas.hpp"

#include <vector>

class Animation
{
public:
    Animation() = default;
    explicit Animation(const TextureAtlas* atlas);

    void setAtlas(const TextureAtlas* atlas);
    void addFrame(const std::string& regionName, float duration = 0.1f);
    void addFrames(const std::string& prefix, int count, float duration = 0.1f);

    void update(float deltaTime);
    void reset();

    void play();
    void pause();
    void stop();

    void setLooping(bool looping) { _looping = looping; }
    bool isLooping() const { return _looping; }

    void setSpeed(float speed) { _speed = speed; }
    float getSpeed() const { return _speed; }

    bool isPlaying() const { return _playing; }
    bool isFinished() const { return _finished; }

    int getCurrentFrameIndex() const { return _currentFrame; }
    int getFrameCount() const { return static_cast<int>(_frames.size()); }

    const AnimationFrame* getCurrentFrame() const;
    Rectangle getCurrentRegion() const;

    void draw(float x, float y, Color tint = WHITE) const;
    void drawScaled(float x, float y, float scale, Color tint = WHITE) const;
    void drawEx(Vector2 position, float rotation, float scale, Color tint = WHITE) const;

private:
    void advanceFrame();

    const TextureAtlas* _atlas = nullptr;
    std::vector<AnimationFrame> _frames;

    int _currentFrame = 0;
    float _frameTimer = 0.0f;

    bool _playing = false;
    bool _looping = true;
    bool _finished = false;
    float _speed = 1.0f;
};

#endif
