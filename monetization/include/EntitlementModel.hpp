#ifndef ENTITLEMENT_MODEL_HPP
#define ENTITLEMENT_MODEL_HPP

#include "PaymentTypes.hpp"

#include <string>
#include <unordered_map>
#include <vector>

struct EntitlementModel
{
    std::unordered_map<std::string, Entitlement> entitlements;

    bool hasEntitlement(const std::string& productId) const
    {
        return entitlements.find(productId) != entitlements.end();
    }

    void update(const std::vector<Entitlement>& newEntitlements)
    {
        for (const auto& entitlement : newEntitlements)
            entitlements[entitlement.productId] = entitlement;
    }

    void clear()
    {
        entitlements.clear();
    }
};

#endif
