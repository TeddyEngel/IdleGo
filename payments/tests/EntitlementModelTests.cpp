#include <gtest/gtest.h>

#include "EntitlementModel.hpp"

TEST(EntitlementModelTests, HasEntitlement_WhenEmpty_ReturnsFalse)
{
    // Arrange
    EntitlementModel model;

    // Act
    bool result = model.hasEntitlement("product_1");

    // Assert
    EXPECT_FALSE(result);
}

TEST(EntitlementModelTests, HasEntitlement_AfterUpdate_ReturnsTrue)
{
    // Arrange
    EntitlementModel model;
    std::vector<Entitlement> entitlements = {
        {"product_1", "txn_123", 1000}
    };

    // Act
    model.update(entitlements);

    // Assert
    EXPECT_TRUE(model.hasEntitlement("product_1"));
}

TEST(EntitlementModelTests, HasEntitlement_ForDifferentProduct_ReturnsFalse)
{
    // Arrange
    EntitlementModel model;
    std::vector<Entitlement> entitlements = {
        {"product_1", "txn_123", 1000}
    };
    model.update(entitlements);

    // Act
    bool result = model.hasEntitlement("product_2");

    // Assert
    EXPECT_FALSE(result);
}

TEST(EntitlementModelTests, Update_WithMultipleEntitlements_AddsAll)
{
    // Arrange
    EntitlementModel model;
    std::vector<Entitlement> entitlements = {
        {"product_1", "txn_123", 1000},
        {"product_2", "txn_456", 2000},
        {"product_3", "txn_789", 3000}
    };

    // Act
    model.update(entitlements);

    // Assert
    EXPECT_TRUE(model.hasEntitlement("product_1"));
    EXPECT_TRUE(model.hasEntitlement("product_2"));
    EXPECT_TRUE(model.hasEntitlement("product_3"));
}

TEST(EntitlementModelTests, Update_WithDuplicateProduct_OverwritesExisting)
{
    // Arrange
    EntitlementModel model;
    std::vector<Entitlement> initial = {
        {"product_1", "txn_old", 1000}
    };
    model.update(initial);

    std::vector<Entitlement> updated = {
        {"product_1", "txn_new", 2000}
    };

    // Act
    model.update(updated);

    // Assert
    EXPECT_TRUE(model.hasEntitlement("product_1"));
    EXPECT_EQ("txn_new", model.entitlements.at("product_1").transactionId);
}

TEST(EntitlementModelTests, Clear_AfterUpdate_RemovesAllEntitlements)
{
    // Arrange
    EntitlementModel model;
    std::vector<Entitlement> entitlements = {
        {"product_1", "txn_123", 1000},
        {"product_2", "txn_456", 2000}
    };
    model.update(entitlements);

    // Act
    model.clear();

    // Assert
    EXPECT_FALSE(model.hasEntitlement("product_1"));
    EXPECT_FALSE(model.hasEntitlement("product_2"));
    EXPECT_TRUE(model.entitlements.empty());
}


