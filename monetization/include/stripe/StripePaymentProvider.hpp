#ifndef STRIPE_PAYMENT_PROVIDER_HPP
#define STRIPE_PAYMENT_PROVIDER_HPP

#include "IPaymentProvider.hpp"
#include "stripe/PaymentBackendClient.hpp"

#include <memory>
#include <string>
#include <vector>

class IPaymentBridge;

class StripePaymentProvider : public IPaymentProvider
{
public:
    StripePaymentProvider(
        std::unique_ptr<PaymentBackendClient> backendClient,
        std::unique_ptr<IPaymentBridge> paymentBridge,
        const std::string& playerId
    );

    PaymentProviderType getProviderType() const override;
    void startPurchase(const std::string& productId, PurchaseCallback callback) override;
    std::vector<Entitlement> getEntitlements() const override;
    void refreshEntitlements(std::function<void(bool)> callback) override;
    void update(float deltaTime) override;

    void setPlayerId(const std::string& playerId);

private:
    void onCheckoutSessionCreated(bool success, const CheckoutSession& session, const std::string& productId, PurchaseCallback callback);
    void onCheckoutCompleted(bool success, const std::string& sessionId, PurchaseCallback callback);
    void onPaymentVerified(bool success, const std::string& productId, const std::string& sessionId, PurchaseCallback callback);

    std::unique_ptr<PaymentBackendClient> _backendClient;
    std::unique_ptr<IPaymentBridge> _paymentBridge;
    std::string _playerId;
    std::vector<Entitlement> _entitlements;
    std::string _pendingProductId;
};

#endif
