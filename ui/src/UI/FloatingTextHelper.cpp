#include "UI/FloatingTextHelper.hpp"

#include "Element.hpp"
#include "UI/FloatingText.hpp"
#include "UI/Label.hpp"

std::unordered_map<std::string, double> FloatingTextHelper::_lastSpawnTimes;

void FloatingTextHelper::spawnDeltaUp(Element& parent, const Font& font, Label& label, const BigNumber& delta, Vector2 offset)
{
    spawnDelta(parent, font, label, delta, { 0.0f, -1.0f }, { offset.x, offset.y - 20 });
}

void FloatingTextHelper::spawnDeltaDown(Element& parent, const Font& font, Label& label, const BigNumber& delta, Vector2 offset)
{
    spawnDelta(parent, font, label, delta, { 0.0f, 1.0f }, { offset.x, offset.y + 20 });
}

void FloatingTextHelper::spawnDeltaLeft(Element& parent, const Font& font, Label& label, const BigNumber& delta, Vector2 offset)
{
    spawnDelta(parent, font, label, delta, { -1.0f, 0.0f }, { offset.x - 20, offset.y });
}

void FloatingTextHelper::spawnDeltaRight(Element& parent, const Font& font, Label& label, const BigNumber& delta, Vector2 offset)
{
    spawnDelta(parent, font, label, delta, { 1.0f, 0.0f }, { offset.x + 20, offset.y });
}

void FloatingTextHelper::spawnDeltaUp(Element& parent, const Font& font, const std::string& channelId, int x, int y, const BigNumber& delta)
{
    spawnDelta(parent, font, channelId, x, y, delta, { 0.0f, -1.0f });
}

void FloatingTextHelper::spawnDeltaDown(Element& parent, const Font& font, const std::string& channelId, int x, int y, const BigNumber& delta)
{
    spawnDelta(parent, font, channelId, x, y, delta, { 0.0f, 1.0f });
}

void FloatingTextHelper::spawnText(Element& parent, const Font& font, const std::string& channelId, int x, int y, const std::string& text, Color color)
{
    double now = GetTime();
    double& lastSpawnTime = _lastSpawnTimes[channelId];

    if (now - lastSpawnTime < kMinSpawnInterval)
        return;

    lastSpawnTime = now;

    float speed = 30.0f;
    float duration = 1.0f;
    float fontSize = font.baseSize * 1.7f;
    Vector2 direction = { 0.0f, 1.0f };

    parent.addChild<FloatingText>("", font, text, x, y, fontSize, 4.0f, color, direction, speed, duration);
}

void FloatingTextHelper::spawnDelta(Element& parent, const Font& font, const std::string& channelId, int x, int y, const BigNumber& delta, Vector2 direction)
{
    if (delta.isZero())
        return;

    double now = GetTime();
    double& lastSpawnTime = _lastSpawnTimes[channelId];

    if (now - lastSpawnTime < kMinSpawnInterval)
        return;

    lastSpawnTime = now;
    doSpawn(parent, font, x, y, delta, direction);
}

void FloatingTextHelper::spawnDelta(Element& parent, const Font& font, Label& label, const BigNumber& delta, Vector2 direction, Vector2 offset)
{
    if (delta.isZero())
        return;

    const std::string& channelId = label.getId();
    double now = GetTime();
    double& lastSpawnTime = _lastSpawnTimes[channelId];

    if (now - lastSpawnTime < kMinSpawnInterval)
        return;

    lastSpawnTime = now;
    doSpawn(parent, font, label.getX() + static_cast<int>(offset.x), label.getY() + static_cast<int>(offset.y), delta, direction);
}

void FloatingTextHelper::doSpawn(Element& parent, const Font& font, int x, int y, const BigNumber& delta, Vector2 direction)
{
    if (delta.isZero())
        return;

    std::string text = delta.isPositive() ? "+" + delta.toString() : delta.toString();
    Color color = delta.isPositive() ? DARKGREEN : RED;
    float speed = 30.0f;
    float duration = 1.0f;
    float fontSize = font.baseSize * 1.7f;

    parent.addChild<FloatingText>("", font, text, x, y, fontSize, 4.0f, color, direction, speed, duration);
}
