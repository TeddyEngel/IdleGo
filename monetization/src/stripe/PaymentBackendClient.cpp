#include "stripe/PaymentBackendClient.hpp"

#include "net/IHttpClient.hpp"
#include "UrlUtils.hpp"

#include <nlohmann/json.hpp>

PaymentBackendClient::PaymentBackendClient(std::unique_ptr<IHttpClient> httpClient, const std::string& backendUrl)
    : _httpClient(std::move(httpClient))
    , _backendUrl(backendUrl)
{
}

PaymentBackendClient::~PaymentBackendClient() = default;

void PaymentBackendClient::createCheckoutSession(const std::string& playerId, const std::string& productId, CheckoutSessionCallback callback)
{
    nlohmann::json requestBody;
    requestBody["playerId"] = playerId;
    requestBody["productId"] = productId;

    HttpHeaders headers;
    headers["Content-Type"] = "application/json";

    std::string url = _backendUrl + "/checkout-session";

    _httpClient->post(url, requestBody.dump(), headers,
        [callback](const HttpResponse& response)
        {
            if (!response.success)
            {
                callback(false, CheckoutSession{});
                return;
            }

            try
            {
                auto json = nlohmann::json::parse(response.body);
                CheckoutSession session;
                session.sessionId = json.value("sessionId", "");
                session.checkoutUrl = json.value("checkoutUrl", "");
                callback(true, session);
            }
            catch (const std::exception&)
            {
                callback(false, CheckoutSession{});
            }
        }
    );
}

void PaymentBackendClient::fetchEntitlements(const std::string& playerId, EntitlementsCallback callback)
{
    HttpHeaders headers;
    headers["Content-Type"] = "application/json";

    std::string url = _backendUrl + "/entitlements?playerId=" + UrlUtils::encodeQueryParameter(playerId);

    _httpClient->get(url, headers,
        [callback](const HttpResponse& response)
        {
            if (!response.success)
            {
                callback(false, {});
                return;
            }

            try
            {
                auto json = nlohmann::json::parse(response.body);
                std::vector<Entitlement> entitlements;

                if (json.contains("entitlements") && json["entitlements"].is_array())
                {
                    for (const auto& item : json["entitlements"])
                    {
                        Entitlement entitlement;
                        entitlement.productId = item.value("productId", "");
                        entitlement.transactionId = item.value("transactionId", "");
                        entitlement.grantedAt = item.value("grantedAt", 0);
                        entitlements.push_back(entitlement);
                    }
                }

                callback(true, entitlements);
            }
            catch (const std::exception&)
            {
                callback(false, {});
            }
        }
    );
}

void PaymentBackendClient::verifyPayment(const std::string& sessionId, VerifyCallback callback)
{
    nlohmann::json requestBody;
    requestBody["sessionId"] = sessionId;

    HttpHeaders headers;
    headers["Content-Type"] = "application/json";

    std::string url = _backendUrl + "/verify-payment";

    _httpClient->post(url, requestBody.dump(), headers,
        [callback](const HttpResponse& response)
        {
            if (!response.success)
            {
                callback(false, "");
                return;
            }

            try
            {
                auto json = nlohmann::json::parse(response.body);
                bool verified = json.value("verified", false);
                std::string productId = json.value("productId", "");
                callback(verified, productId);
            }
            catch (const std::exception&)
            {
                callback(false, "");
            }
        }
    );
}

void PaymentBackendClient::update(float deltaTime)
{
    if (_httpClient)
        _httpClient->update(deltaTime);
}
