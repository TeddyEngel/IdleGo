#ifndef PAYMENT_BACKEND_CLIENT_HPP
#define PAYMENT_BACKEND_CLIENT_HPP

#include "PaymentTypes.hpp"

#include <functional>
#include <memory>
#include <string>
#include <vector>

class IHttpClient;

struct CheckoutSession
{
    std::string sessionId;
    std::string checkoutUrl;
};

class PaymentBackendClient
{
public:
    using CheckoutSessionCallback = std::function<void(bool success, const CheckoutSession& session)>;
    using EntitlementsCallback = std::function<void(bool success, const std::vector<Entitlement>& entitlements)>;
    using VerifyCallback = std::function<void(bool success, const std::string& productId)>;

    PaymentBackendClient(std::unique_ptr<IHttpClient> httpClient, const std::string& backendUrl);
    ~PaymentBackendClient();

    void createCheckoutSession(const std::string& playerId, const std::string& productId, CheckoutSessionCallback callback);
    void fetchEntitlements(const std::string& playerId, EntitlementsCallback callback);
    void verifyPayment(const std::string& sessionId, VerifyCallback callback);
    void update(float deltaTime);

private:
    std::unique_ptr<IHttpClient> _httpClient;
    std::string _backendUrl;
};

#endif
