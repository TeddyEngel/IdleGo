#include <gtest/gtest.h>

#include "MathUtils.hpp"

#include <cmath>

class MathUtilsTests : public ::testing::Test
{
};

TEST_F(MathUtilsTests, ApplyScalingCurve_WithNoneCurve_ReturnsOne)
{
    // Arrange
    ScalingCurve curve = ScalingCurve::None;

    // Act
    float result = MathUtils::applyScalingCurve(curve, 100.0f, 2.0f);

    // Assert
    EXPECT_FLOAT_EQ(1.0f, result);
}

TEST_F(MathUtilsTests, ApplyScalingCurve_WithLinearCurve_ReturnsInputValue)
{
    // Arrange
    ScalingCurve curve = ScalingCurve::Linear;
    float value = 5.0f;

    // Act
    float result = MathUtils::applyScalingCurve(curve, value, 2.0f);

    // Assert
    EXPECT_FLOAT_EQ(5.0f, result);
}

TEST_F(MathUtilsTests, ApplyScalingCurve_WithSqrtCurve_ReturnsSqrtOfValue)
{
    // Arrange
    ScalingCurve curve = ScalingCurve::Sqrt;
    float value = 9.0f;

    // Act
    float result = MathUtils::applyScalingCurve(curve, value, 2.0f);

    // Assert
    EXPECT_FLOAT_EQ(3.0f, result);
}

TEST_F(MathUtilsTests, ApplyScalingCurve_WithLogCurve_ReturnsLogOfValuePlusOne)
{
    // Arrange
    ScalingCurve curve = ScalingCurve::Log;
    float value = 10.0f;

    // Act
    float result = MathUtils::applyScalingCurve(curve, value, 2.0f);

    // Assert
    EXPECT_FLOAT_EQ(std::log(11.0f), result);
}

TEST_F(MathUtilsTests, ApplyScalingCurve_WithExponentialCurve_ReturnsPowOfBase)
{
    // Arrange
    ScalingCurve curve = ScalingCurve::Exponential;
    float value = 5.0f;
    float base = 2.0f;

    // Act
    float result = MathUtils::applyScalingCurve(curve, value, base);

    // Assert
    EXPECT_FLOAT_EQ(std::pow(2.0f, 4.0f), result);
}

TEST_F(MathUtilsTests, ApplyScalingCurve_WithExponentialAndDifferentBase_UsesCorrectBase)
{
    // Arrange
    ScalingCurve curve = ScalingCurve::Exponential;
    float value = 3.0f;
    float base = 3.0f;

    // Act
    float result = MathUtils::applyScalingCurve(curve, value, base);

    // Assert
    EXPECT_FLOAT_EQ(std::pow(3.0f, 2.0f), result);
}
