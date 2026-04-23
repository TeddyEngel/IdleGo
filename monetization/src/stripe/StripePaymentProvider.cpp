#include "stripe/StripePaymentProvider.hpp"

#include "stripe/bridges/IPaymentBridge.hpp"

StripePaymentProvider::StripePaymentProvider(
    std::unique_ptr<PaymentBackendClient> backendClient,
    std::unique_ptr<IPaymentBridge> paymentBridge,
    const std::string& playerId
)
    : _backendClient(std::move(backendClient))
    , _paymentBridge(std::move(paymentBridge))
    , _playerId(playerId)
{
}

PaymentProviderType StripePaymentProvider::getProviderType() const
{
    return PaymentProviderType::Stripe;
}

void StripePaymentProvider::startPurchase(const std::string& productId, PurchaseCallback callback)
{
    if (!_backendClient || !_paymentBridge)
    {
        if (callback)
        {
            PurchaseHandle handle;
            handle.productId = productId;
            callback(handle, PurchaseStatus::Failed);
        }
        return;
    }

    _pendingProductId = productId;

    _backendClient->createCheckoutSession(_playerId, productId,
        [this, productId, callback](bool success, const CheckoutSession& session)
        {
            onCheckoutSessionCreated(success, session, productId, callback);
        }
    );
}

std::vector<Entitlement> StripePaymentProvider::getEntitlements() const
{
    return _entitlements;
}

void StripePaymentProvider::refreshEntitlements(std::function<void(bool)> callback)
{
    if (!_backendClient)
    {
        if (callback)
            callback(false);
        return;
    }

    _backendClient->fetchEntitlements(_playerId,
        [this, callback](bool success, const std::vector<Entitlement>& entitlements)
        {
            if (success)
                _entitlements = entitlements;

            if (callback)
                callback(success);
        }
    );
}

void StripePaymentProvider::update(float deltaTime)
{
    if (_backendClient)
        _backendClient->update(deltaTime);

    if (_paymentBridge)
        _paymentBridge->update(deltaTime);
}

void StripePaymentProvider::setPlayerId(const std::string& playerId)
{
    _playerId = playerId;
}

void StripePaymentProvider::onCheckoutSessionCreated(bool success, const CheckoutSession& session, const std::string& productId, PurchaseCallback callback)
{
    if (!success)
    {
        if (callback)
        {
            PurchaseHandle handle;
            handle.productId = productId;
            callback(handle, PurchaseStatus::Failed);
        }
        return;
    }

    _paymentBridge->openCheckout(session.checkoutUrl,
        [this, callback, sessionId = session.sessionId](bool checkoutSuccess, const std::string& returnedSessionId)
        {
            onCheckoutCompleted(checkoutSuccess, returnedSessionId.empty() ? sessionId : returnedSessionId, callback);
        }
    );
}

void StripePaymentProvider::onCheckoutCompleted(bool success, const std::string& sessionId, PurchaseCallback callback)
{
    if (!success)
    {
        if (callback)
        {
            PurchaseHandle handle;
            handle.productId = _pendingProductId;
            callback(handle, PurchaseStatus::Cancelled);
        }
        return;
    }

    _backendClient->verifyPayment(sessionId,
        [this, callback, sessionId](bool verified, const std::string& productId)
        {
            onPaymentVerified(verified, productId, sessionId, callback);
        }
    );
}

void StripePaymentProvider::onPaymentVerified(bool success, const std::string& productId, const std::string& sessionId, PurchaseCallback callback)
{
    PurchaseHandle handle;
    handle.id = sessionId;
    handle.productId = productId.empty() ? _pendingProductId : productId;

    if (callback)
        callback(handle, success ? PurchaseStatus::Succeeded : PurchaseStatus::Failed);

    _pendingProductId.clear();
}
