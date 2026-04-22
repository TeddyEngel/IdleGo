#ifndef WEB_PAYMENT_BRIDGE_HPP
#define WEB_PAYMENT_BRIDGE_HPP

#include "IPaymentBridge.hpp"

class WebPaymentBridge : public IPaymentBridge
{
public:
    WebPaymentBridge() = default;

    void openCheckout(const std::string& checkoutUrl, CompletionCallback callback) override;
    void update(float deltaTime) override;

private:
    CompletionCallback _pendingCallback;
};

#endif
