#include <gtest/gtest.h>

#include "FormatUtils.hpp"

class FormatUtilsTests : public ::testing::Test
{
};

TEST_F(FormatUtilsTests, FormatNumber_WithZero_ReturnsZeroString)
{
    // Arrange
    int64_t value = 0;

    // Act
    std::string result = FormatUtils::formatNumber(value);

    // Assert
    EXPECT_EQ("0", result);
}

TEST_F(FormatUtilsTests, FormatNumber_WithSmallValue_ReturnsPlainNumber)
{
    // Arrange
    int64_t value = 999;

    // Act
    std::string result = FormatUtils::formatNumber(value);

    // Assert
    EXPECT_EQ("999", result);
}

TEST_F(FormatUtilsTests, FormatNumber_WithThousands_ReturnsKSuffix)
{
    // Arrange
    int64_t value = 1500;

    // Act
    std::string result = FormatUtils::formatNumber(value);

    // Assert
    EXPECT_EQ("1.50k", result);
}

TEST_F(FormatUtilsTests, FormatNumber_WithTenThousand_ReturnsOneDecimal)
{
    // Arrange
    int64_t value = 10000;

    // Act
    std::string result = FormatUtils::formatNumber(value);

    // Assert
    EXPECT_EQ("10.0k", result);
}

TEST_F(FormatUtilsTests, FormatNumber_WithHundredThousand_ReturnsNoDecimal)
{
    // Arrange
    int64_t value = 100000;

    // Act
    std::string result = FormatUtils::formatNumber(value);

    // Assert
    EXPECT_EQ("100k", result);
}

TEST_F(FormatUtilsTests, FormatNumber_WithMillion_ReturnsMSuffix)
{
    // Arrange
    int64_t value = 1500000;

    // Act
    std::string result = FormatUtils::formatNumber(value);

    // Assert
    EXPECT_EQ("1.50m", result);
}

TEST_F(FormatUtilsTests, FormatNumber_WithBillion_ReturnsBSuffix)
{
    // Arrange
    int64_t value = 1000000000LL;

    // Act
    std::string result = FormatUtils::formatNumber(value);

    // Assert
    EXPECT_EQ("1.00b", result);
}

TEST_F(FormatUtilsTests, FormatNumber_WithTrillion_ReturnsTSuffix)
{
    // Arrange
    int64_t value = 1000000000000LL;

    // Act
    std::string result = FormatUtils::formatNumber(value);

    // Assert
    EXPECT_EQ("1.00t", result);
}

TEST_F(FormatUtilsTests, FormatNumber_WithNegativeValue_ReturnsNegativeFormatted)
{
    // Arrange
    int64_t value = -1000;

    // Act
    std::string result = FormatUtils::formatNumber(value);

    // Assert
    EXPECT_EQ("-1.00k", result);
}

TEST_F(FormatUtilsTests, FormatGold_WithSmallValue_ReturnsGSuffix)
{
    // Arrange
    int64_t value = 100;

    // Act
    std::string result = FormatUtils::formatGold(value);

    // Assert
    EXPECT_EQ("100g", result);
}

TEST_F(FormatUtilsTests, FormatGold_WithThousands_ReturnsKgSuffix)
{
    // Arrange
    int64_t value = 1000;

    // Act
    std::string result = FormatUtils::formatGold(value);

    // Assert
    EXPECT_EQ("1.00kg", result);
}

TEST_F(FormatUtilsTests, FormatGold_WithMillion_ReturnsMgSuffix)
{
    // Arrange
    int64_t value = 1000000;

    // Act
    std::string result = FormatUtils::formatGold(value);

    // Assert
    EXPECT_EQ("1.00mg", result);
}
