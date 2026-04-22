#ifndef DESKTOP_PAYMENT_BRIDGE_HPP
#define DESKTOP_PAYMENT_BRIDGE_HPP

#include "IPaymentBridge.hpp"

class DesktopPaymentBridge : public IPaymentBridge
{
public:
    DesktopPaymentBridge() = default;

    void openCheckout(const std::string& checkoutUrl, CompletionCallback callback) override;
    void update(float deltaTime) override;

private:
    void openUrlInBrowser(const std::string& url);

    CompletionCallback _pendingCallback;
};

#endif
