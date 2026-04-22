#include <gtest/gtest.h>

#include "UI/TextUtils.hpp"
#include "BigNumber.hpp"

class TextUtilsTests : public ::testing::Test
{
};

TEST_F(TextUtilsTests, FormatTimer_WithIntegerSeconds_ReturnsFormattedString)
{
    // Arrange
    float fiveSeconds = 5.0f;
    float tenSeconds = 10.0f;
    float zeroSeconds = 0.0f;

    // Act & Assert
    EXPECT_EQ("5.00s", FormatTimer(fiveSeconds));
    EXPECT_EQ("10.00s", FormatTimer(tenSeconds));
    EXPECT_EQ("0.00s", FormatTimer(zeroSeconds));
}

TEST_F(TextUtilsTests, FormatTimer_WithDecimalSeconds_ReturnsFormattedString)
{
    // Arrange
    float threeAndHalf = 3.5f;
    float oneAndQuarter = 1.25f;

    // Act & Assert
    EXPECT_EQ("3.50s", FormatTimer(threeAndHalf));
    EXPECT_EQ("1.25s", FormatTimer(oneAndQuarter));
}

TEST_F(TextUtilsTests, FormatQuantityPrefix_WithName_ReturnsNameWithColonSpace)
{
    // Arrange
    std::string gold = "Gold";
    std::string stone = "Stone";

    // Act & Assert
    EXPECT_EQ("Gold: ", FormatQuantityPrefix(gold));
    EXPECT_EQ("Stone: ", FormatQuantityPrefix(stone));
}

TEST_F(TextUtilsTests, FormatQuantityValue_WithCurrentAndMax_ReturnsFormattedFraction)
{
    // Arrange
    BigNumber current1(50), max1(100);
    BigNumber current2(0), max2(1000);

    // Act & Assert
    EXPECT_EQ("50 / 100", FormatQuantityValue(current1, max1));
    EXPECT_EQ("0 / 1000", FormatQuantityValue(current2, max2));
}

TEST_F(TextUtilsTests, FormatBonus_WithNameAndValue_ReturnsPercentageFormat)
{
    // Arrange
    float fiftyPercent = 0.5f;
    float hundredPercent = 1.0f;
    float twentyFivePercent = 0.25f;

    // Act & Assert
    EXPECT_EQ("Speed: +50%", FormatBonus("Speed", fiftyPercent));
    EXPECT_EQ("Damage: +100%", FormatBonus("Damage", hundredPercent));
    EXPECT_EQ("Defense: +25%", FormatBonus("Defense", twentyFivePercent));
}

TEST_F(TextUtilsTests, FormatDuration_WithMinutesOnly_ReturnsMinutesFormat)
{
    // Arrange
    float fiveMinutes = 300.0f;
    float thirtyMinutes = 1800.0f;
    float zeroMinutes = 0.0f;

    // Act & Assert
    EXPECT_EQ("5m", FormatDuration(fiveMinutes));
    EXPECT_EQ("30m", FormatDuration(thirtyMinutes));
    EXPECT_EQ("0m", FormatDuration(zeroMinutes));
}

TEST_F(TextUtilsTests, FormatDuration_WithHoursAndMinutes_ReturnsHoursMinutesFormat)
{
    // Arrange
    float oneHour = 3600.0f;
    float oneHourThirty = 5400.0f;
    float twoHoursFifteen = 8100.0f;

    // Act & Assert
    EXPECT_EQ("1h 0m", FormatDuration(oneHour));
    EXPECT_EQ("1h 30m", FormatDuration(oneHourThirty));
    EXPECT_EQ("2h 15m", FormatDuration(twoHoursFifteen));
}

TEST_F(TextUtilsTests, FormatDuration_WithPartialMinutes_TruncatesSeconds)
{
    // Arrange
    float ninetySeconds = 90.0f;
    float almostTwoMinutes = 119.0f;

    // Act & Assert
    EXPECT_EQ("1m", FormatDuration(ninetySeconds));
    EXPECT_EQ("1m", FormatDuration(almostTwoMinutes));
}
