#ifndef TEXT_UTILS_HPP
#define TEXT_UTILS_HPP

#include "raylib.h"

#include <string>

class BigNumber;

void DrawStrike(const char* text, int x, int y, int fontSize, Color color);
void DrawStrikeEx(Font font, const char* text, Vector2 position, float fontSize, float spacing, Color color);

void DrawTextOutline(const char* text, int x, int y, int fontSize, Color textColor, Color outlineColor, int outlineSize = 1);
void DrawTextOutlineEx(Font font, const char* text, Vector2 position, float fontSize, float spacing, Color textColor, Color outlineColor, int outlineSize = 1);
void DrawTextShadowEx(Font font, const char* text, Vector2 position, float fontSize, float spacing, Color textColor, Color shadowColor, int shadowOffset = 1);

std::string FormatTimer(float secondsRemaining);
std::string FormatQuantityPrefix(const std::string& name);
std::string FormatQuantityValue(const BigNumber& current, const BigNumber& max);
std::string FormatBonus(const std::string& name, float bonus);
std::string FormatDuration(float seconds);

std::string WrapText(const std::string& text, Font font, float fontSize, float spacing, float maxWidth);

#endif
