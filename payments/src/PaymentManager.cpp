#include "PaymentManager.hpp"

#include "events/EventBus.hpp"
#include "events/EntitlementsUpdatedEvent.hpp"
#include "events/PurchaseFailedEvent.hpp"
#include "events/PurchaseStartedEvent.hpp"
#include "events/PurchaseSucceededEvent.hpp"
#include "interfaces/IUserIdentityProvider.hpp"
#include "IPaymentProvider.hpp"

PaymentManager::PaymentManager(EventBus& eventBus, std::unique_ptr<IPaymentProvider> paymentProvider, IUserIdentityProvider& userIdentityProvider)
    : _eventBus(eventBus)
    , _paymentProvider(std::move(paymentProvider))
    , _userIdentityProvider(userIdentityProvider)
{
}

bool PaymentManager::init()
{
    refreshEntitlements();
    return true;
}

void PaymentManager::deinit()
{
}

void PaymentManager::update(float deltaTime)
{
    if (_paymentProvider)
        _paymentProvider->update(deltaTime);
}

void PaymentManager::startPurchase(const std::string& productId)
{
    if (!_paymentProvider)
        return;

    _eventBus.emit(PurchaseStartedEvent{productId});

    _paymentProvider->startPurchase(productId,
        [this](const PurchaseHandle& handle, PurchaseStatus status)
        {
            onPurchaseCompleted(handle, status);
        }
    );
}

bool PaymentManager::hasEntitlement(const std::string& productId) const
{
    return _entitlementModel.hasEntitlement(productId);
}

const EntitlementModel& PaymentManager::getEntitlementModel() const
{
    return _entitlementModel;
}

void PaymentManager::refreshEntitlements()
{
    if (!_paymentProvider)
        return;

    _paymentProvider->refreshEntitlements(
        [this](bool success)
        {
            onEntitlementsRefreshed(success);
        }
    );
}

void PaymentManager::reset()
{
    _entitlementModel.clear();
}

const std::string& PaymentManager::getPlayerId() const
{
    return _userIdentityProvider.getId();
}

void PaymentManager::onPurchaseCompleted(const PurchaseHandle& handle, PurchaseStatus status)
{
    switch (status)
    {
        case PurchaseStatus::Succeeded:
            _eventBus.emit(PurchaseSucceededEvent{handle.productId, handle.id});
            refreshEntitlements();
            break;

        case PurchaseStatus::Failed:
            _eventBus.emit(PurchaseFailedEvent{handle.productId, "Payment failed"});
            break;

        case PurchaseStatus::Cancelled:
            _eventBus.emit(PurchaseFailedEvent{handle.productId, "Payment cancelled"});
            break;

        case PurchaseStatus::Pending:
            break;
    }
}

void PaymentManager::onEntitlementsRefreshed(bool success)
{
    if (!success || !_paymentProvider)
        return;

    auto entitlements = _paymentProvider->getEntitlements();
    _entitlementModel.update(entitlements);
    _eventBus.emit(EntitlementsUpdatedEvent{});
}
