#ifndef PLURAL_RULES_HPP
#define PLURAL_RULES_HPP

#include <string>

enum class PluralCategory
{
    Zero,
    One,
    Two,
    Few,
    Many,
    Other
};

namespace PluralRules
{

// English, German, Spanish, Italian, Portuguese (Brazil)
// Rule: 1 -> one, else other
inline PluralCategory getEnglishCategory(int count)
{
    if (count == 1)
        return PluralCategory::One;
    return PluralCategory::Other;
}

// French, Portuguese (Portugal)
// Rule: 0-1 -> one, else other
inline PluralCategory getFrenchCategory(int count)
{
    if (count == 0 || count == 1)
        return PluralCategory::One;
    return PluralCategory::Other;
}

// Russian, Ukrainian, Serbian, Croatian, Bosnian
// Rule: complex based on last two digits
inline PluralCategory getRussianCategory(int count)
{
    int mod10 = count % 10;
    int mod100 = count % 100;

    if (mod10 == 1 && mod100 != 11)
        return PluralCategory::One;
    if (mod10 >= 2 && mod10 <= 4 && (mod100 < 12 || mod100 > 14))
        return PluralCategory::Few;
    if (mod10 == 0 || (mod10 >= 5 && mod10 <= 9) || (mod100 >= 11 && mod100 <= 14))
        return PluralCategory::Many;
    return PluralCategory::Other;
}

// Polish
// Rule: similar to Russian but different boundaries
inline PluralCategory getPolishCategory(int count)
{
    int mod10 = count % 10;
    int mod100 = count % 100;

    if (count == 1)
        return PluralCategory::One;
    if (mod10 >= 2 && mod10 <= 4 && (mod100 < 12 || mod100 > 14))
        return PluralCategory::Few;
    if (mod10 == 0 || mod10 == 1 || (mod10 >= 5 && mod10 <= 9) || (mod100 >= 12 && mod100 <= 14))
        return PluralCategory::Many;
    return PluralCategory::Other;
}

// Arabic
// Rule: uses all 6 categories
inline PluralCategory getArabicCategory(int count)
{
    if (count == 0)
        return PluralCategory::Zero;
    if (count == 1)
        return PluralCategory::One;
    if (count == 2)
        return PluralCategory::Two;

    int mod100 = count % 100;
    if (mod100 >= 3 && mod100 <= 10)
        return PluralCategory::Few;
    if (mod100 >= 11 && mod100 <= 99)
        return PluralCategory::Many;
    return PluralCategory::Other;
}

// Chinese, Japanese, Korean, Vietnamese, Thai, Indonesian
// Rule: no plural forms, always other
inline PluralCategory getAsianCategory(int)
{
    return PluralCategory::Other;
}

// Get plural rule function by locale code
inline PluralCategory (*getRuleForLocale(const std::string& locale))(int)
{
    // Extract base language from locale (e.g., "en-US" -> "en")
    std::string lang = locale;
    size_t dashPos = locale.find('-');
    if (dashPos != std::string::npos)
        lang = locale.substr(0, dashPos);

    // French family
    if (lang == "fr" || lang == "pt")
        return getFrenchCategory;

    // Slavic (Russian-like)
    if (lang == "ru" || lang == "uk" || lang == "sr" || lang == "hr" || lang == "bs")
        return getRussianCategory;

    // Polish
    if (lang == "pl")
        return getPolishCategory;

    // Arabic
    if (lang == "ar")
        return getArabicCategory;

    // Asian languages (no plural)
    if (lang == "zh" || lang == "ja" || lang == "ko" || lang == "vi" || lang == "th" || lang == "id")
        return getAsianCategory;

    // Default: English-like (de, es, it, nl, etc.)
    return getEnglishCategory;
}

inline std::string categoryToString(PluralCategory category)
{
    switch (category)
    {
        case PluralCategory::Zero: return "zero";
        case PluralCategory::One: return "one";
        case PluralCategory::Two: return "two";
        case PluralCategory::Few: return "few";
        case PluralCategory::Many: return "many";
        case PluralCategory::Other: return "other";
    }
    return "other";
}

}

#endif
