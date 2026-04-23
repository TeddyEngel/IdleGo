#include "Animation.hpp"

Animation::Animation(const TextureAtlas* atlas)
    : _atlas(atlas)
{
}

void Animation::setAtlas(const TextureAtlas* atlas)
{
    _atlas = atlas;
}

void Animation::addFrame(const std::string& regionName, float duration)
{
    _frames.push_back(AnimationFrame{regionName, duration});
}

void Animation::addFrames(const std::string& prefix, int count, float duration)
{
    for (int i = 0; i < count; ++i)
        addFrame(prefix + std::to_string(i), duration);
}

void Animation::update(float deltaTime)
{
    if (!_playing || _frames.empty() || _finished)
        return;

    _frameTimer += deltaTime * _speed;

    const AnimationFrame* frame = getCurrentFrame();
    if (!frame)
        return;

    while (_frameTimer >= frame->duration)
    {
        _frameTimer -= frame->duration;
        advanceFrame();

        if (_finished)
            break;

        frame = getCurrentFrame();
        if (!frame)
            break;
    }
}

void Animation::reset()
{
    _currentFrame = 0;
    _frameTimer = 0.0f;
    _finished = false;
}

void Animation::play()
{
    _playing = true;
    if (_finished)
        reset();
}

void Animation::pause()
{
    _playing = false;
}

void Animation::stop()
{
    _playing = false;
    reset();
}

const AnimationFrame* Animation::getCurrentFrame() const
{
    if (_frames.empty() || _currentFrame < 0 || _currentFrame >= static_cast<int>(_frames.size()))
        return nullptr;
    return &_frames[_currentFrame];
}

Rectangle Animation::getCurrentRegion() const
{
    if (!_atlas)
        return Rectangle{0, 0, 0, 0};

    const AnimationFrame* frame = getCurrentFrame();
    if (!frame)
        return Rectangle{0, 0, 0, 0};

    return _atlas->getRegion(frame->regionName);
}

void Animation::draw(float x, float y, Color tint) const
{
    if (!_atlas)
        return;

    const AnimationFrame* frame = getCurrentFrame();
    if (!frame)
        return;

    _atlas->draw(frame->regionName, x, y, tint);
}

void Animation::drawScaled(float x, float y, float scale, Color tint) const
{
    if (!_atlas)
        return;

    const AnimationFrame* frame = getCurrentFrame();
    if (!frame)
        return;

    _atlas->drawScaled(frame->regionName, x, y, scale, tint);
}

void Animation::drawEx(Vector2 position, float rotation, float scale, Color tint) const
{
    if (!_atlas)
        return;

    const AnimationFrame* frame = getCurrentFrame();
    if (!frame)
        return;

    _atlas->drawEx(frame->regionName, position, rotation, scale, tint);
}

void Animation::advanceFrame()
{
    ++_currentFrame;

    if (_currentFrame >= static_cast<int>(_frames.size()))
    {
        if (_looping)
            _currentFrame = 0;
        else
        {
            _currentFrame = static_cast<int>(_frames.size()) - 1;
            _finished = true;
            _playing = false;
        }
    }
}
