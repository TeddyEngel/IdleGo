#ifndef PAYMENT_TYPES_HPP
#define PAYMENT_TYPES_HPP

#include <string>
#include <cstdint>

enum class PaymentProviderType
{
    Stripe,
    Steam
};

enum class PurchaseStatus
{
    Pending,
    Succeeded,
    Failed,
    Cancelled
};

struct PurchaseHandle
{
    std::string id;
    std::string productId;
};

struct Entitlement
{
    std::string productId;
    std::string transactionId;
    int64_t grantedAt;
};

#endif
