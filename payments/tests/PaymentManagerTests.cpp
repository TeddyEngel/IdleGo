#include <gtest/gtest.h>

#include "PaymentManager.hpp"

#include "events/EventBus.hpp"
#include "events/EntitlementsUpdatedEvent.hpp"
#include "events/PurchaseFailedEvent.hpp"
#include "events/PurchaseStartedEvent.hpp"
#include "events/PurchaseSucceededEvent.hpp"
#include "IPaymentProvider.hpp"
#include "NullUserIdentityProvider.hpp"

class MockPaymentProvider : public IPaymentProvider
{
public:
    PaymentProviderType getProviderType() const override
    {
        return PaymentProviderType::Stripe;
    }

    void startPurchase(const std::string& productId, PurchaseCallback callback) override
    {
        lastPurchaseProductId = productId;
        purchaseCallback = callback;
        startPurchaseCalled = true;
    }

    std::vector<Entitlement> getEntitlements() const override
    {
        return entitlements;
    }

    void refreshEntitlements(std::function<void(bool)> callback) override
    {
        refreshCallback = callback;
        refreshEntitlementsCalled = true;
    }

    void update(float deltaTime) override
    {
        lastDeltaTime = deltaTime;
        updateCalled = true;
    }

    void simulatePurchaseSuccess(const std::string& transactionId)
    {
        if (purchaseCallback)
            purchaseCallback(PurchaseHandle{transactionId, lastPurchaseProductId}, PurchaseStatus::Succeeded);
    }

    void simulatePurchaseFailure()
    {
        if (purchaseCallback)
            purchaseCallback(PurchaseHandle{"", lastPurchaseProductId}, PurchaseStatus::Failed);
    }

    void simulatePurchaseCancelled()
    {
        if (purchaseCallback)
            purchaseCallback(PurchaseHandle{"", lastPurchaseProductId}, PurchaseStatus::Cancelled);
    }

    void simulateRefreshSuccess()
    {
        if (refreshCallback)
            refreshCallback(true);
    }

    void simulateRefreshFailure()
    {
        if (refreshCallback)
            refreshCallback(false);
    }

    std::string lastPurchaseProductId;
    PurchaseCallback purchaseCallback;
    std::function<void(bool)> refreshCallback;
    std::vector<Entitlement> entitlements;
    float lastDeltaTime = 0.0f;
    bool startPurchaseCalled = false;
    bool refreshEntitlementsCalled = false;
    bool updateCalled = false;
};

class PaymentManagerTests : public ::testing::Test
{
protected:
    void SetUp() override
    {
        auto provider = std::make_unique<MockPaymentProvider>();
        mockProvider = provider.get();
        manager = std::make_unique<PaymentManager>(eventBus, std::move(provider), userIdentityProvider);
    }

    void TearDown() override
    {
        if (manager)
            manager->deinit();
    }

    EventBus eventBus;
    NullUserIdentityProvider userIdentityProvider{"test-player-123"};
    MockPaymentProvider* mockProvider = nullptr;
    std::unique_ptr<PaymentManager> manager;
};

TEST_F(PaymentManagerTests, Init_WhenCalled_ReturnsTrue)
{
    // Act
    bool result = manager->init();

    // Assert
    EXPECT_TRUE(result);
}

TEST_F(PaymentManagerTests, Init_WhenCalled_RefreshesEntitlements)
{
    // Act
    manager->init();

    // Assert
    EXPECT_TRUE(mockProvider->refreshEntitlementsCalled);
}

TEST_F(PaymentManagerTests, StartPurchase_WhenCalled_CallsProviderStartPurchase)
{
    // Arrange
    manager->init();

    // Act
    manager->startPurchase("premium_upgrade");

    // Assert
    EXPECT_TRUE(mockProvider->startPurchaseCalled);
    EXPECT_EQ("premium_upgrade", mockProvider->lastPurchaseProductId);
}

TEST_F(PaymentManagerTests, StartPurchase_WhenCalled_EmitsPurchaseStartedEvent)
{
    // Arrange
    manager->init();
    bool eventReceived = false;
    std::string receivedProductId;
    auto handle = eventBus.sink<PurchaseStartedEvent>().subscribe(
        [&](const PurchaseStartedEvent& event) {
            eventReceived = true;
            receivedProductId = event.productId;
        });

    // Act
    manager->startPurchase("premium_upgrade");

    // Assert
    EXPECT_TRUE(eventReceived);
    EXPECT_EQ("premium_upgrade", receivedProductId);

    eventBus.sink<PurchaseStartedEvent>().unsubscribe(handle);
}

TEST_F(PaymentManagerTests, StartPurchase_OnSuccess_EmitsPurchaseSucceededEvent)
{
    // Arrange
    manager->init();
    bool eventReceived = false;
    std::string receivedProductId;
    auto handle = eventBus.sink<PurchaseSucceededEvent>().subscribe(
        [&](const PurchaseSucceededEvent& event) {
            eventReceived = true;
            receivedProductId = event.productId;
        });

    // Act
    manager->startPurchase("premium_upgrade");
    mockProvider->simulatePurchaseSuccess("txn_123");

    // Assert
    EXPECT_TRUE(eventReceived);
    EXPECT_EQ("premium_upgrade", receivedProductId);

    eventBus.sink<PurchaseSucceededEvent>().unsubscribe(handle);
}

TEST_F(PaymentManagerTests, StartPurchase_OnFailure_EmitsPurchaseFailedEvent)
{
    // Arrange
    manager->init();
    bool eventReceived = false;
    std::string receivedProductId;
    auto handle = eventBus.sink<PurchaseFailedEvent>().subscribe(
        [&](const PurchaseFailedEvent& event) {
            eventReceived = true;
            receivedProductId = event.productId;
        });

    // Act
    manager->startPurchase("premium_upgrade");
    mockProvider->simulatePurchaseFailure();

    // Assert
    EXPECT_TRUE(eventReceived);
    EXPECT_EQ("premium_upgrade", receivedProductId);

    eventBus.sink<PurchaseFailedEvent>().unsubscribe(handle);
}

TEST_F(PaymentManagerTests, StartPurchase_OnCancelled_EmitsPurchaseFailedEvent)
{
    // Arrange
    manager->init();
    bool eventReceived = false;
    auto handle = eventBus.sink<PurchaseFailedEvent>().subscribe(
        [&](const PurchaseFailedEvent& event) {
            eventReceived = true;
        });

    // Act
    manager->startPurchase("premium_upgrade");
    mockProvider->simulatePurchaseCancelled();

    // Assert
    EXPECT_TRUE(eventReceived);

    eventBus.sink<PurchaseFailedEvent>().unsubscribe(handle);
}

TEST_F(PaymentManagerTests, StartPurchase_OnSuccess_RefreshesEntitlements)
{
    // Arrange
    manager->init();
    mockProvider->refreshEntitlementsCalled = false;

    // Act
    manager->startPurchase("premium_upgrade");
    mockProvider->simulatePurchaseSuccess("txn_123");

    // Assert
    EXPECT_TRUE(mockProvider->refreshEntitlementsCalled);
}

TEST_F(PaymentManagerTests, HasEntitlement_WhenNoEntitlements_ReturnsFalse)
{
    // Arrange
    manager->init();

    // Act
    bool result = manager->hasEntitlement("premium_upgrade");

    // Assert
    EXPECT_FALSE(result);
}

TEST_F(PaymentManagerTests, HasEntitlement_AfterRefresh_ReturnsTrue)
{
    // Arrange
    manager->init();
    mockProvider->entitlements = {{"premium_upgrade", "txn_123", 1000}};
    mockProvider->simulateRefreshSuccess();

    // Act
    bool result = manager->hasEntitlement("premium_upgrade");

    // Assert
    EXPECT_TRUE(result);
}

TEST_F(PaymentManagerTests, RefreshEntitlements_OnSuccess_EmitsEntitlementsUpdatedEvent)
{
    // Arrange
    manager->init();
    mockProvider->refreshEntitlementsCalled = false;
    bool eventReceived = false;
    auto handle = eventBus.sink<EntitlementsUpdatedEvent>().subscribe(
        [&](const EntitlementsUpdatedEvent&) {
            eventReceived = true;
        });

    // Act
    manager->refreshEntitlements();
    mockProvider->simulateRefreshSuccess();

    // Assert
    EXPECT_TRUE(eventReceived);

    eventBus.sink<EntitlementsUpdatedEvent>().unsubscribe(handle);
}

TEST_F(PaymentManagerTests, RefreshEntitlements_OnFailure_DoesNotEmitEvent)
{
    // Arrange
    manager->init();
    bool eventReceived = false;
    auto handle = eventBus.sink<EntitlementsUpdatedEvent>().subscribe(
        [&](const EntitlementsUpdatedEvent&) {
            eventReceived = true;
        });

    // Act
    manager->refreshEntitlements();
    mockProvider->simulateRefreshFailure();

    // Assert
    EXPECT_FALSE(eventReceived);

    eventBus.sink<EntitlementsUpdatedEvent>().unsubscribe(handle);
}

TEST_F(PaymentManagerTests, Reset_ClearsEntitlements)
{
    // Arrange
    manager->init();
    mockProvider->entitlements = {{"premium_upgrade", "txn_123", 1000}};
    mockProvider->simulateRefreshSuccess();
    EXPECT_TRUE(manager->hasEntitlement("premium_upgrade"));

    // Act
    manager->reset();

    // Assert
    EXPECT_FALSE(manager->hasEntitlement("premium_upgrade"));
}

TEST_F(PaymentManagerTests, GetPlayerId_ReturnsUserIdentityProviderId)
{
    // Arrange
    manager->init();

    // Act
    const std::string& playerId = manager->getPlayerId();

    // Assert
    EXPECT_EQ(userIdentityProvider.getId(), playerId);
}

TEST_F(PaymentManagerTests, Update_CallsProviderUpdate)
{
    // Arrange
    manager->init();

    // Act
    manager->update(0.016f);

    // Assert
    EXPECT_TRUE(mockProvider->updateCalled);
    EXPECT_FLOAT_EQ(0.016f, mockProvider->lastDeltaTime);
}

TEST_F(PaymentManagerTests, GetEntitlementModel_ReturnsModel)
{
    // Arrange
    manager->init();
    mockProvider->entitlements = {{"premium_upgrade", "txn_123", 1000}};
    mockProvider->simulateRefreshSuccess();

    // Act
    const EntitlementModel& model = manager->getEntitlementModel();

    // Assert
    EXPECT_TRUE(model.hasEntitlement("premium_upgrade"));
}
