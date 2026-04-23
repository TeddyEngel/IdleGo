#ifndef I_PAYMENT_PROVIDER_HPP
#define I_PAYMENT_PROVIDER_HPP

#include "PaymentTypes.hpp"

#include <vector>
#include <string>
#include <functional>

class IPaymentProvider
{
public:
    using PurchaseCallback = std::function<void(const PurchaseHandle&, PurchaseStatus)>;

    virtual ~IPaymentProvider() = default;

    virtual PaymentProviderType getProviderType() const = 0;
    virtual void startPurchase(const std::string& productId, PurchaseCallback callback) = 0;
    virtual std::vector<Entitlement> getEntitlements() const = 0;
    virtual void refreshEntitlements(std::function<void(bool)> callback) = 0;
    virtual void update(float deltaTime) = 0;
};

#endif
