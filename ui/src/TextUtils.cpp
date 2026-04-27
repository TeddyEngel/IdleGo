#include "TextUtils.hpp"

#include "BigNumber.hpp"

#include <format>
#include <sstream>

void DrawStrike(const char* text, int x, int y, int fontSize, Color color)
{
    DrawText(text, x, y, fontSize, color);
    
    int textWidth = MeasureText(text, fontSize);
    int lineY = y + static_cast<int>(fontSize * 0.6f);
    
    DrawLine(x, lineY, x + textWidth, lineY, color);
}

void DrawStrikeEx(Font font, const char* text, Vector2 position, float fontSize, float spacing, Color color)
{
    DrawTextEx(font, text, position, fontSize, spacing, color);
    
    Vector2 textSize = MeasureTextEx(font, text, fontSize, spacing);
    int lineY = static_cast<int>(position.y + fontSize * 0.6f);
    
    DrawLine(static_cast<int>(position.x), lineY, 
             static_cast<int>(position.x + textSize.x), lineY, color);
}

void DrawTextOutline(const char* text, int x, int y, int fontSize, Color textColor, Color outlineColor, int outlineSize)
{
    DrawText(text, x - outlineSize, y - outlineSize, fontSize, outlineColor);
    DrawText(text, x + outlineSize, y - outlineSize, fontSize, outlineColor);
    DrawText(text, x - outlineSize, y + outlineSize, fontSize, outlineColor);
    DrawText(text, x + outlineSize, y + outlineSize, fontSize, outlineColor);
    DrawText(text, x, y, fontSize, textColor);
}

void DrawTextOutlineEx(Font font, const char* text, Vector2 position, float fontSize, float spacing, Color textColor, Color outlineColor, int outlineSize)
{
    float offset = static_cast<float>(outlineSize);
    DrawTextEx(font, text, { position.x - offset, position.y - offset }, fontSize, spacing, outlineColor);
    DrawTextEx(font, text, { position.x + offset, position.y - offset }, fontSize, spacing, outlineColor);
    DrawTextEx(font, text, { position.x - offset, position.y + offset }, fontSize, spacing, outlineColor);
    DrawTextEx(font, text, { position.x + offset, position.y + offset }, fontSize, spacing, outlineColor);
    DrawTextEx(font, text, position, fontSize, spacing, textColor);
}

void DrawTextShadowEx(Font font, const char* text, Vector2 position, float fontSize, float spacing, Color textColor, Color shadowColor, int shadowOffset)
{
    float offset = static_cast<float>(shadowOffset);
    DrawTextEx(font, text, { position.x + offset, position.y + offset }, fontSize, spacing, shadowColor);
    DrawTextEx(font, text, position, fontSize, spacing, textColor);
}

std::string FormatTimer(float secondsRemaining)
{
    return std::format("{:.2f}s", secondsRemaining);
}

std::string FormatQuantity(int current, int max, const std::string& name)
{
    return std::format("{}: {} / {}", name, current, max);
}

std::string FormatQuantityPrefix(const std::string& name)
{
    return std::format("{}: ", name);
}

std::string FormatQuantityValue(const BigNumber& current, const BigNumber& max)
{
    return current.toString() + " / " + max.toString();
}

std::string FormatBonus(const std::string& name, float bonus)
{
    return std::format("{}: +{:.0f}%", name, bonus * 100.0f);
}

std::string FormatDuration(float seconds)
{
    int totalSeconds = static_cast<int>(seconds);
    int hours = totalSeconds / 3600;
    int minutes = (totalSeconds % 3600) / 60;

    if (hours > 0)
        return std::format("{}h {}m", hours, minutes);
    return std::format("{}m", minutes);
}

std::string WrapText(const std::string& text, Font font, float fontSize, float spacing, float maxWidth)
{
    std::string result;
    std::string currentLine;
    std::istringstream stream(text);
    std::string word;

    while (stream >> word)
    {
        std::string testLine = currentLine.empty() ? word : currentLine + " " + word;
        Vector2 textSize = MeasureTextEx(font, testLine.c_str(), fontSize, spacing);

        if (textSize.x > maxWidth && !currentLine.empty())
        {
            if (!result.empty())
                result += "\n";
            result += currentLine;
            currentLine = word;
        }
        else
            currentLine = testLine;
    }

    if (!currentLine.empty())
    {
        if (!result.empty())
            result += "\n";
        result += currentLine;
    }

    return result;
}
