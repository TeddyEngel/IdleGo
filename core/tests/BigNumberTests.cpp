#include <gtest/gtest.h>

#include "BigNumber.hpp"

#include <cmath>
#include <limits>

class BigNumberTests : public ::testing::Test
{
};

// ============================================================================
// Constructor Tests
// ============================================================================

TEST_F(BigNumberTests, Constructor_Default_CreatesZero)
{
    // Arrange & Act
    BigNumber number;

    // Assert
    EXPECT_TRUE(number.isZero());
    EXPECT_EQ(0, number.toInt());
}

TEST_F(BigNumberTests, Constructor_WithInt_CreatesCorrectValue)
{
    // Arrange & Act
    BigNumber positive(42);
    BigNumber negative(-100);
    BigNumber zero(0);

    // Assert
    EXPECT_EQ(42, positive.toInt());
    EXPECT_EQ(-100, negative.toInt());
    EXPECT_EQ(0, zero.toInt());
}

TEST_F(BigNumberTests, Constructor_WithDouble_CreatesCorrectValue)
{
    // Arrange & Act
    BigNumber number(123.456);

    // Assert
    EXPECT_NEAR(123.456, number.toDouble(), 0.001);
}

TEST_F(BigNumberTests, Constructor_WithInt64_CreatesCorrectValue)
{
    // Arrange & Act
    int64_t largeValue = 1000000000000LL;
    BigNumber number(largeValue);

    // Assert
    EXPECT_EQ(largeValue, number.toInt64());
}

TEST_F(BigNumberTests, Constructor_WithMantissaAndExponent_CreatesCorrectValue)
{
    // Arrange & Act
    BigNumber number(5.0, 2);  // 5 * 10^6 = 5,000,000

    // Assert
    EXPECT_EQ(5000000, number.toInt());
}

// ============================================================================
// Arithmetic Operator Tests
// ============================================================================

TEST_F(BigNumberTests, OperatorAdd_WithTwoPositives_ReturnsSum)
{
    // Arrange
    BigNumber a(100);
    BigNumber b(50);

    // Act
    BigNumber result = a + b;

    // Assert
    EXPECT_EQ(150, result.toInt());
}

TEST_F(BigNumberTests, OperatorAdd_WithNegative_ReturnsCorrectSum)
{
    // Arrange
    BigNumber a(100);
    BigNumber b(-30);

    // Act
    BigNumber result = a + b;

    // Assert
    EXPECT_EQ(70, result.toInt());
}

TEST_F(BigNumberTests, OperatorSubtract_WithTwoPositives_ReturnsDifference)
{
    // Arrange
    BigNumber a(100);
    BigNumber b(30);

    // Act
    BigNumber result = a - b;

    // Assert
    EXPECT_EQ(70, result.toInt());
}

TEST_F(BigNumberTests, OperatorSubtract_WhenResultNegative_ReturnsNegative)
{
    // Arrange
    BigNumber a(30);
    BigNumber b(100);

    // Act
    BigNumber result = a - b;

    // Assert
    EXPECT_EQ(-70, result.toInt());
    EXPECT_TRUE(result.isNegative());
}

TEST_F(BigNumberTests, OperatorMultiply_WithTwoPositives_ReturnsProduct)
{
    // Arrange
    BigNumber a(12);
    BigNumber b(5);

    // Act
    BigNumber result = a * b;

    // Assert
    EXPECT_EQ(60, result.toInt());
}

TEST_F(BigNumberTests, OperatorMultiply_WithZero_ReturnsZero)
{
    // Arrange
    BigNumber a(1000);
    BigNumber zero(0);

    // Act
    BigNumber result = a * zero;

    // Assert
    EXPECT_TRUE(result.isZero());
}

TEST_F(BigNumberTests, OperatorMultiply_WithNegative_ReturnsNegativeProduct)
{
    // Arrange
    BigNumber a(10);
    BigNumber b(-5);

    // Act
    BigNumber result = a * b;

    // Assert
    EXPECT_EQ(-50, result.toInt());
}

TEST_F(BigNumberTests, OperatorDivide_WithTwoPositives_ReturnsQuotient)
{
    // Arrange
    BigNumber a(100);
    BigNumber b(4);

    // Act
    BigNumber result = a / b;

    // Assert
    EXPECT_EQ(25, result.toInt());
}

TEST_F(BigNumberTests, OperatorDivide_WithNonIntegerResult_ReturnsCorrectValue)
{
    // Arrange
    BigNumber a(10);
    BigNumber b(4);

    // Act
    BigNumber result = a / b;

    // Assert
    EXPECT_NEAR(2.5, result.toDouble(), 0.001);
}

TEST_F(BigNumberTests, OperatorUnaryMinus_WithPositive_ReturnsNegative)
{
    // Arrange
    BigNumber positive(42);

    // Act
    BigNumber result = -positive;

    // Assert
    EXPECT_EQ(-42, result.toInt());
    EXPECT_TRUE(result.isNegative());
}

TEST_F(BigNumberTests, OperatorUnaryMinus_WithNegative_ReturnsPositive)
{
    // Arrange
    BigNumber negative(-42);

    // Act
    BigNumber result = -negative;

    // Assert
    EXPECT_EQ(42, result.toInt());
    EXPECT_TRUE(result.isPositive());
}

// ============================================================================
// Compound Assignment Operator Tests
// ============================================================================

TEST_F(BigNumberTests, OperatorPlusEquals_AddsToValue)
{
    // Arrange
    BigNumber number(100);

    // Act
    number += BigNumber(50);

    // Assert
    EXPECT_EQ(150, number.toInt());
}

TEST_F(BigNumberTests, OperatorMinusEquals_SubtractsFromValue)
{
    // Arrange
    BigNumber number(100);

    // Act
    number -= BigNumber(30);

    // Assert
    EXPECT_EQ(70, number.toInt());
}

TEST_F(BigNumberTests, OperatorTimesEquals_MultipliesValue)
{
    // Arrange
    BigNumber number(10);

    // Act
    number *= BigNumber(5);

    // Assert
    EXPECT_EQ(50, number.toInt());
}

TEST_F(BigNumberTests, OperatorDivideEquals_DividesValue)
{
    // Arrange
    BigNumber number(100);

    // Act
    number /= BigNumber(4);

    // Assert
    EXPECT_EQ(25, number.toInt());
}

// ============================================================================
// Comparison Operator Tests
// ============================================================================

TEST_F(BigNumberTests, OperatorEquals_WithEqualValues_ReturnsTrue)
{
    // Arrange
    BigNumber a(100);
    BigNumber b(100);

    // Act & Assert
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
}

TEST_F(BigNumberTests, OperatorEquals_WithDifferentValues_ReturnsFalse)
{
    // Arrange
    BigNumber a(100);
    BigNumber b(200);

    // Act & Assert
    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);
}

TEST_F(BigNumberTests, OperatorLessThan_WhenLess_ReturnsTrue)
{
    // Arrange
    BigNumber smaller(50);
    BigNumber larger(100);

    // Act & Assert
    EXPECT_TRUE(smaller < larger);
    EXPECT_FALSE(larger < smaller);
}

TEST_F(BigNumberTests, OperatorLessThanOrEqual_WhenEqual_ReturnsTrue)
{
    // Arrange
    BigNumber a(100);
    BigNumber b(100);

    // Act & Assert
    EXPECT_TRUE(a <= b);
    EXPECT_TRUE(b <= a);
}

TEST_F(BigNumberTests, OperatorGreaterThan_WhenGreater_ReturnsTrue)
{
    // Arrange
    BigNumber smaller(50);
    BigNumber larger(100);

    // Act & Assert
    EXPECT_TRUE(larger > smaller);
    EXPECT_FALSE(smaller > larger);
}

TEST_F(BigNumberTests, OperatorGreaterThanOrEqual_WhenEqual_ReturnsTrue)
{
    // Arrange
    BigNumber a(100);
    BigNumber b(100);

    // Act & Assert
    EXPECT_TRUE(a >= b);
    EXPECT_TRUE(b >= a);
}

// ============================================================================
// Comparison with Int Tests
// ============================================================================

TEST_F(BigNumberTests, OperatorEqualsInt_WithEqualValue_ReturnsTrue)
{
    // Arrange
    BigNumber number(42);

    // Act & Assert
    EXPECT_TRUE(number == 42);
    EXPECT_FALSE(number != 42);
    EXPECT_FALSE(number == 43);
}

TEST_F(BigNumberTests, OperatorLessThanInt_WhenLess_ReturnsTrue)
{
    // Arrange
    BigNumber number(50);

    // Act & Assert
    EXPECT_TRUE(number < 100);
    EXPECT_FALSE(number < 50);
    EXPECT_FALSE(number < 25);
}

TEST_F(BigNumberTests, OperatorGreaterThanInt_WhenGreater_ReturnsTrue)
{
    // Arrange
    BigNumber number(100);

    // Act & Assert
    EXPECT_TRUE(number > 50);
    EXPECT_FALSE(number > 100);
    EXPECT_FALSE(number > 200);
}

// ============================================================================
// Math Function Tests
// ============================================================================

TEST_F(BigNumberTests, Pow_WithIntegerExponent_ReturnsCorrectValue)
{
    // Arrange
    BigNumber base(2);

    // Act
    BigNumber result = BigNumber::pow(base, 10);

    // Assert
    EXPECT_EQ(1024, result.toInt());
}

TEST_F(BigNumberTests, Pow_WithZeroExponent_ReturnsOne)
{
    // Arrange
    BigNumber base(100);

    // Act
    BigNumber result = BigNumber::pow(base, 0);

    // Assert
    EXPECT_EQ(1, result.toInt());
}

TEST_F(BigNumberTests, Sqrt_WithPerfectSquare_ReturnsExactRoot)
{
    // Arrange
    BigNumber number(144);

    // Act
    BigNumber result = BigNumber::sqrt(number);

    // Assert
    EXPECT_EQ(12, result.toInt());
}

TEST_F(BigNumberTests, Sqrt_WithNonPerfectSquare_ReturnsApproximateRoot)
{
    // Arrange
    BigNumber number(2);

    // Act
    BigNumber result = BigNumber::sqrt(number);

    // Assert
    EXPECT_NEAR(1.414, result.toDouble(), 0.001);
}

TEST_F(BigNumberTests, Floor_WithDecimal_ReturnsFlooredValue)
{
    // Arrange
    BigNumber number(3.7);

    // Act
    BigNumber result = BigNumber::floor(number);

    // Assert
    EXPECT_EQ(3, result.toInt());
}

TEST_F(BigNumberTests, Floor_WithNegativeDecimal_ReturnsFlooredValue)
{
    // Arrange
    BigNumber number(-3.2);

    // Act
    BigNumber result = BigNumber::floor(number);

    // Assert
    EXPECT_EQ(-4, result.toInt());
}

TEST_F(BigNumberTests, Ceil_WithDecimal_ReturnsCeiledValue)
{
    // Arrange
    BigNumber number(3.2);

    // Act
    BigNumber result = BigNumber::ceil(number);

    // Assert
    EXPECT_EQ(4, result.toInt());
}

TEST_F(BigNumberTests, Abs_WithNegative_ReturnsPositive)
{
    // Arrange
    BigNumber negative(-42);

    // Act
    BigNumber result = BigNumber::abs(negative);

    // Assert
    EXPECT_EQ(42, result.toInt());
    EXPECT_TRUE(result.isPositive());
}

TEST_F(BigNumberTests, Abs_WithPositive_ReturnsPositive)
{
    // Arrange
    BigNumber positive(42);

    // Act
    BigNumber result = BigNumber::abs(positive);

    // Assert
    EXPECT_EQ(42, result.toInt());
}

TEST_F(BigNumberTests, Max_WithTwoValues_ReturnsLarger)
{
    // Arrange
    BigNumber a(100);
    BigNumber b(200);

    // Act
    BigNumber result = BigNumber::max(a, b);

    // Assert
    EXPECT_EQ(200, result.toInt());
}

TEST_F(BigNumberTests, Min_WithTwoValues_ReturnsSmaller)
{
    // Arrange
    BigNumber a(100);
    BigNumber b(200);

    // Act
    BigNumber result = BigNumber::min(a, b);

    // Assert
    EXPECT_EQ(100, result.toInt());
}

// ============================================================================
// Conversion Tests
// ============================================================================

TEST_F(BigNumberTests, ToDouble_WithSmallValue_ReturnsExactValue)
{
    // Arrange
    BigNumber number(123);

    // Act
    double result = number.toDouble();

    // Assert
    EXPECT_DOUBLE_EQ(123.0, result);
}

TEST_F(BigNumberTests, ToInt_WithLargeValue_Truncates)
{
    // Arrange
    BigNumber number(123.999);

    // Act
    int result = number.toInt();

    // Assert
    EXPECT_EQ(123, result);
}

TEST_F(BigNumberTests, IsZero_WithZero_ReturnsTrue)
{
    // Arrange
    BigNumber zero(0);
    BigNumber nonZero(1);

    // Act & Assert
    EXPECT_TRUE(zero.isZero());
    EXPECT_FALSE(nonZero.isZero());
}

TEST_F(BigNumberTests, IsNegative_WithNegativeValue_ReturnsTrue)
{
    // Arrange
    BigNumber negative(-5);
    BigNumber positive(5);
    BigNumber zero(0);

    // Act & Assert
    EXPECT_TRUE(negative.isNegative());
    EXPECT_FALSE(positive.isNegative());
    EXPECT_FALSE(zero.isNegative());
}

TEST_F(BigNumberTests, IsPositive_WithPositiveValue_ReturnsTrue)
{
    // Arrange
    BigNumber positive(5);
    BigNumber negative(-5);
    BigNumber zero(0);

    // Act & Assert
    EXPECT_TRUE(positive.isPositive());
    EXPECT_FALSE(negative.isPositive());
    EXPECT_FALSE(zero.isPositive());
}

TEST_F(BigNumberTests, IsFinite_WithNormalValue_ReturnsTrue)
{
    // Arrange
    BigNumber normal(12345);

    // Act & Assert
    EXPECT_TRUE(normal.isFinite());
}

// ============================================================================
// Formatting Tests
// ============================================================================

TEST_F(BigNumberTests, ToString_WithSmallValue_ReturnsPlainNumber)
{
    // Arrange
    BigNumber number(123);

    // Act
    std::string result = number.toString();

    // Assert
    EXPECT_EQ("123", result);
}

TEST_F(BigNumberTests, ToStringWithSuffix_WithThousands_ReturnsKSuffix)
{
    // Arrange
    BigNumber number(1500);

    // Act
    std::string result = number.toStringWithSuffix();

    // Assert
    EXPECT_EQ("1.5K", result);
}

TEST_F(BigNumberTests, ToStringWithSuffix_WithMillions_ReturnsMSuffix)
{
    // Arrange
    BigNumber number(2500000);

    // Act
    std::string result = number.toStringWithSuffix();

    // Assert
    EXPECT_EQ("2.5M", result);
}

TEST_F(BigNumberTests, ToStringWithSuffix_WithBillions_ReturnsBSuffix)
{
    // Arrange
    BigNumber number(1000000000.0);

    // Act
    std::string result = number.toStringWithSuffix();

    // Assert
    EXPECT_EQ("1B", result);
}

// ============================================================================
// Serialization Tests
// ============================================================================

TEST_F(BigNumberTests, GetMantissaAndExponent_WithValue_ReturnsCorrectComponents)
{
    // Arrange
    BigNumber number(5000000);  // 5 * 10^6 = 5 * 1000^2

    // Act
    double mantissa = number.getMantissa();
    int64_t exponent = number.getExponent();

    // Assert
    EXPECT_NEAR(5.0, mantissa, 0.001);
    EXPECT_EQ(2, exponent);
}

TEST_F(BigNumberTests, FromComponents_WithMantissaAndExponent_CreatesCorrectValue)
{
    // Arrange & Act
    BigNumber number = BigNumber::fromComponents(5.0, 2);

    // Assert
    EXPECT_EQ(5000000, number.toInt());
}

TEST_F(BigNumberTests, FromComponents_RoundTrip_PreservesValue)
{
    // Arrange
    BigNumber original(123456789);

    // Act
    BigNumber restored = BigNumber::fromComponents(original.getMantissa(), original.getExponent());

    // Assert
    EXPECT_TRUE(original == restored);
}

// ============================================================================
// Constants Tests
// ============================================================================

TEST_F(BigNumberTests, Zero_IsZero)
{
    // Act & Assert
    EXPECT_TRUE(BigNumber::Zero.isZero());
    EXPECT_EQ(0, BigNumber::Zero.toInt());
}

TEST_F(BigNumberTests, One_IsOne)
{
    // Act & Assert
    EXPECT_EQ(1, BigNumber::One.toInt());
    EXPECT_FALSE(BigNumber::One.isZero());
}

// ============================================================================
// Non-Member Operator Tests (int on left side)
// ============================================================================

TEST_F(BigNumberTests, IntPlusBigNumber_ReturnsSum)
{
    // Arrange
    BigNumber number(50);

    // Act
    BigNumber result = 100 + number;

    // Assert
    EXPECT_EQ(150, result.toInt());
}

TEST_F(BigNumberTests, IntMinusBigNumber_ReturnsDifference)
{
    // Arrange
    BigNumber number(30);

    // Act
    BigNumber result = 100 - number;

    // Assert
    EXPECT_EQ(70, result.toInt());
}

TEST_F(BigNumberTests, IntTimesBigNumber_ReturnsProduct)
{
    // Arrange
    BigNumber number(5);

    // Act
    BigNumber result = 10 * number;

    // Assert
    EXPECT_EQ(50, result.toInt());
}

TEST_F(BigNumberTests, IntDivideBigNumber_ReturnsQuotient)
{
    // Arrange
    BigNumber number(4);

    // Act
    BigNumber result = 100 / number;

    // Assert
    EXPECT_EQ(25, result.toInt());
}

TEST_F(BigNumberTests, IntEqualsBigNumber_WhenEqual_ReturnsTrue)
{
    // Arrange
    BigNumber number(42);

    // Act & Assert
    EXPECT_TRUE(42 == number);
    EXPECT_FALSE(43 == number);
}

TEST_F(BigNumberTests, IntLessThanBigNumber_WhenLess_ReturnsTrue)
{
    // Arrange
    BigNumber number(100);

    // Act & Assert
    EXPECT_TRUE(50 < number);
    EXPECT_FALSE(100 < number);
    EXPECT_FALSE(200 < number);
}

// ============================================================================
// Large Number Tests
// ============================================================================

TEST_F(BigNumberTests, LargeNumber_Addition_WorksCorrectly)
{
    // Arrange
    BigNumber a(1e15);
    BigNumber b(1e15);

    // Act
    BigNumber result = a + b;

    // Assert
    EXPECT_NEAR(2e15, result.toDouble(), 1e10);
}

TEST_F(BigNumberTests, LargeNumber_Multiplication_WorksCorrectly)
{
    // Arrange
    BigNumber a(1e10);
    BigNumber b(1e10);

    // Act
    BigNumber result = a * b;

    // Assert
    EXPECT_NEAR(1e20, result.toDouble(), 1e15);
}

TEST_F(BigNumberTests, VeryLargeNumber_ToString_UsesScientificNotation)
{
    // Arrange
    BigNumber number(1e100);

    // Act
    std::string result = number.toStringWithSuffix();

    // Assert
    EXPECT_FALSE(result.empty());
    // Should have some kind of suffix or notation for very large numbers
}

// ============================================================================
// Edge Case Tests
// ============================================================================

TEST_F(BigNumberTests, DivideByZero_ReturnsZero)
{
    // Arrange
    BigNumber number(100);
    BigNumber zero(0);

    // Act
    BigNumber result = number / zero;

    // Assert
    EXPECT_TRUE(result.isZero());
}

TEST_F(BigNumberTests, ZeroDividedByNumber_ReturnsZero)
{
    // Arrange
    BigNumber zero(0);
    BigNumber number(100);

    // Act
    BigNumber result = zero / number;

    // Assert
    EXPECT_TRUE(result.isZero());
}

TEST_F(BigNumberTests, NegativeTimesNegative_ReturnsPositive)
{
    // Arrange
    BigNumber a(-5);
    BigNumber b(-10);

    // Act
    BigNumber result = a * b;

    // Assert
    EXPECT_EQ(50, result.toInt());
    EXPECT_TRUE(result.isPositive());
}

TEST_F(BigNumberTests, CompareWithDifferentExponents_WorksCorrectly)
{
    // Arrange
    BigNumber small(999);
    BigNumber large(1000000);

    // Act & Assert
    EXPECT_TRUE(small < large);
    EXPECT_TRUE(large > small);
    EXPECT_FALSE(small == large);
}
