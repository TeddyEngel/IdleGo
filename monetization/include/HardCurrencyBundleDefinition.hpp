#ifndef HARD_CURRENCY_BUNDLE_DEFINITION_HPP
#define HARD_CURRENCY_BUNDLE_DEFINITION_HPP

#include "HardCurrencyBundleType.hpp"

#include <cstdint>
#include <string>

struct HardCurrencyBundleDefinition
{
    HardCurrencyBundleType type;
    std::string productId;
    std::string displayName;
    int64_t currencyAmount;
    int priceInCents;
};

#endif
