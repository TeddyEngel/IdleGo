#include "FormatUtils.hpp"

#include <format>
#include <cmath>

namespace FormatUtils
{

std::string formatNumber(long long value)
{
    if (value < 0)
        return "-" + formatNumber(-value);

    if (value < 1000)
        return std::to_string(value);

    struct Suffix
    {
        long long threshold;
        const char* suffix;
    };

    static const Suffix suffixes[] = {
        { 1'000'000'000'000LL, "t" },
        { 1'000'000'000LL, "b" },
        { 1'000'000LL, "m" },
        { 1'000LL, "k" }
    };

    for (const auto& s : suffixes)
    {
        if (value >= s.threshold)
        {
            double divided = static_cast<double>(value) / s.threshold;
            if (divided >= 100.0)
                return std::format("{:.0f}{}", divided, s.suffix);
            else if (divided >= 10.0)
                return std::format("{:.1f}{}", divided, s.suffix);
            else
                return std::format("{:.2f}{}", divided, s.suffix);
        }
    }

    return std::to_string(value);
}

std::string formatGold(long long value)
{
    return formatNumber(value) + "g";
}

}
