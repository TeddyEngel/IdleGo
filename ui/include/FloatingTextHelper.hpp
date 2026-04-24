#ifndef FLOATING_TEXT_HELPER_HPP
#define FLOATING_TEXT_HELPER_HPP

#include "BigNumber.hpp"
#include "raylib.h"

#include <string>
#include <unordered_map>

class Element;
class Label;

class FloatingTextHelper
{
public:
    static void spawnDeltaUp(Element& parent, const Font& font, Label& label, const BigNumber& delta, Vector2 offset = {0, 0});
    static void spawnDeltaDown(Element& parent, const Font& font, Label& label, const BigNumber& delta, Vector2 offset = {0, 0});
    static void spawnDeltaLeft(Element& parent, const Font& font, Label& label, const BigNumber& delta, Vector2 offset = {0, 0});
    static void spawnDeltaRight(Element& parent, const Font& font, Label& label, const BigNumber& delta, Vector2 offset = {0, 0});

    static void spawnDeltaUp(Element& parent, const Font& font, const std::string& channelId, int x, int y, const BigNumber& delta, float fontSizeMultiplier = 1.7f);
    static void spawnDeltaDown(Element& parent, const Font& font, const std::string& channelId, int x, int y, const BigNumber& delta, float fontSizeMultiplier = 1.7f);

    static void spawnText(Element& parent, const Font& font, const std::string& channelId, int x, int y, const std::string& text, Color color, float fontSizeMultiplier = 1.7f);

private:
    static void spawnDelta(Element& parent, const Font& font, Label& label, const BigNumber& delta, Vector2 direction, Vector2 offset);
    static void spawnDelta(Element& parent, const Font& font, const std::string& channelId, int x, int y, const BigNumber& delta, Vector2 direction, float fontSizeMultiplier);
    static void doSpawn(Element& parent, const Font& font, int x, int y, const BigNumber& delta, Vector2 direction, float fontSizeMultiplier);

    static std::unordered_map<std::string, double> _lastSpawnTimes;
    static constexpr double kMinSpawnInterval = 0.25;
};

#endif
