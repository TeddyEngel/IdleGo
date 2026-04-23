#ifndef HARD_CURRENCY_BUNDLE_TYPE_HPP
#define HARD_CURRENCY_BUNDLE_TYPE_HPP

#include <cstddef>

enum class HardCurrencyBundleType
{
    Small,
    Medium,
    Large,
    Count
};

inline constexpr std::size_t kHardCurrencyBundleTypeCount = static_cast<std::size_t>(HardCurrencyBundleType::Count);

#endif
