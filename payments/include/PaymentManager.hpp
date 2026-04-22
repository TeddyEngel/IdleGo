#ifndef PAYMENT_MANAGER_HPP
#define PAYMENT_MANAGER_HPP

#include "interfaces/ILifecycle.hpp"
#include "EntitlementModel.hpp"
#include "PaymentTypes.hpp"

#include <memory>
#include <string>

class EventBus;
class IPaymentProvider;
class IUserIdentityProvider;

class PaymentManager : public ILifecycle
{
public:
    PaymentManager(EventBus& eventBus, std::unique_ptr<IPaymentProvider> paymentProvider, IUserIdentityProvider& userIdentityProvider);

    bool init() override;
    void deinit() override;
    void update(float deltaTime) override;

    void startPurchase(const std::string& productId);
    bool hasEntitlement(const std::string& productId) const;
    const EntitlementModel& getEntitlementModel() const;
    void refreshEntitlements();
    void reset();

    const std::string& getPlayerId() const;

private:
    void onPurchaseCompleted(const PurchaseHandle& handle, PurchaseStatus status);
    void onEntitlementsRefreshed(bool success);

    EventBus& _eventBus;
    std::unique_ptr<IPaymentProvider> _paymentProvider;
    IUserIdentityProvider& _userIdentityProvider;
    EntitlementModel _entitlementModel;
};

#endif
