#ifndef I_PAYMENT_BRIDGE_HPP
#define I_PAYMENT_BRIDGE_HPP

#include <string>
#include <functional>

class IPaymentBridge
{
public:
    using CompletionCallback = std::function<void(bool success, const std::string& sessionId)>;

    virtual ~IPaymentBridge() = default;

    virtual void openCheckout(const std::string& checkoutUrl, CompletionCallback callback) = 0;
    virtual void update(float deltaTime) = 0;
};

#endif
