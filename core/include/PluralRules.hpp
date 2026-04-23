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

inline PluralCategory getEnglishCategory(int count)
{
    if (count == 1)
        return PluralCategory::One;
    return PluralCategory::Other;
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
