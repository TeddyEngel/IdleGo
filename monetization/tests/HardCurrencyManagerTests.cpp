#include <gtest/gtest.h>

#include "HardCurrencyManager.hpp"

class HardCurrencyManagerTests : public ::testing::Test
{
protected:
    HardCurrencyManager _manager;
};

TEST_F(HardCurrencyManagerTests, GetBalance_WhenInitialized_ReturnsZero)
{
    EXPECT_EQ(0, _manager.getBalance());
}

TEST_F(HardCurrencyManagerTests, SetBalance_WhenCalled_UpdatesBalance)
{
    _manager.setBalance(100);

    EXPECT_EQ(100, _manager.getBalance());
}

TEST_F(HardCurrencyManagerTests, SetBalance_WhenCalled_EmitsSignal)
{
    int64_t signalValue = -1;
    _manager.balanceChanged.subscribe([&signalValue](int64_t balance) {
        signalValue = balance;
    });

    _manager.setBalance(100);

    EXPECT_EQ(100, signalValue);
}

TEST_F(HardCurrencyManagerTests, SetBalance_WhenSameValue_DoesNotEmitSignal)
{
    _manager.setBalance(100);

    int signalCount = 0;
    _manager.balanceChanged.subscribe([&signalCount](int64_t) {
        signalCount++;
    });

    _manager.setBalance(100);

    EXPECT_EQ(0, signalCount);
}

TEST_F(HardCurrencyManagerTests, AddCurrency_WhenPositive_IncreasesBalance)
{
    _manager.addCurrency(50);
    _manager.addCurrency(30);

    EXPECT_EQ(80, _manager.getBalance());
}

TEST_F(HardCurrencyManagerTests, AddCurrency_WhenZero_DoesNotChange)
{
    _manager.setBalance(100);

    _manager.addCurrency(0);

    EXPECT_EQ(100, _manager.getBalance());
}

TEST_F(HardCurrencyManagerTests, AddCurrency_WhenNegative_DoesNotChange)
{
    _manager.setBalance(100);

    _manager.addCurrency(-50);

    EXPECT_EQ(100, _manager.getBalance());
}

TEST_F(HardCurrencyManagerTests, AddCurrency_WhenPositive_EmitsSignal)
{
    int64_t signalValue = -1;
    _manager.balanceChanged.subscribe([&signalValue](int64_t balance) {
        signalValue = balance;
    });

    _manager.addCurrency(100);

    EXPECT_EQ(100, signalValue);
}

TEST_F(HardCurrencyManagerTests, CanAfford_WhenEnough_ReturnsTrue)
{
    _manager.setBalance(100);

    EXPECT_TRUE(_manager.canAfford(50));
    EXPECT_TRUE(_manager.canAfford(100));
}

TEST_F(HardCurrencyManagerTests, CanAfford_WhenNotEnough_ReturnsFalse)
{
    _manager.setBalance(50);

    EXPECT_FALSE(_manager.canAfford(100));
}

TEST_F(HardCurrencyManagerTests, SpendCurrency_WhenCanAfford_DeductsBalance)
{
    _manager.setBalance(100);

    bool result = _manager.spendCurrency(30);

    EXPECT_TRUE(result);
    EXPECT_EQ(70, _manager.getBalance());
}

TEST_F(HardCurrencyManagerTests, SpendCurrency_WhenCannotAfford_ReturnsFalse)
{
    _manager.setBalance(50);

    bool result = _manager.spendCurrency(100);

    EXPECT_FALSE(result);
    EXPECT_EQ(50, _manager.getBalance());
}

TEST_F(HardCurrencyManagerTests, SpendCurrency_WhenCanAfford_EmitsSignal)
{
    _manager.setBalance(100);

    int64_t signalValue = -1;
    _manager.balanceChanged.subscribe([&signalValue](int64_t balance) {
        signalValue = balance;
    });

    _manager.spendCurrency(30);

    EXPECT_EQ(70, signalValue);
}

TEST_F(HardCurrencyManagerTests, SpendCurrency_WhenCannotAfford_DoesNotEmitSignal)
{
    _manager.setBalance(50);

    int signalCount = 0;
    _manager.balanceChanged.subscribe([&signalCount](int64_t) {
        signalCount++;
    });

    _manager.spendCurrency(100);

    EXPECT_EQ(0, signalCount);
}

TEST_F(HardCurrencyManagerTests, Reset_WhenCalled_SetsBalanceToZero)
{
    _manager.setBalance(100);

    _manager.reset();

    EXPECT_EQ(0, _manager.getBalance());
}
