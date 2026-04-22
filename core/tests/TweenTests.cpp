#include <gtest/gtest.h>

#include "Tween.hpp"

class TweenTests : public ::testing::Test
{
};

TEST_F(TweenTests, Constructor_WithValues_SetsInitialValue)
{
    // Arrange & Act
    Tween tween(0.0f, 100.0f, 1.0f);

    // Assert
    EXPECT_FLOAT_EQ(0.0f, tween.getValue());
}

TEST_F(TweenTests, GetProgress_WhenJustCreated_ReturnsZero)
{
    // Arrange
    Tween tween(0.0f, 100.0f, 1.0f);

    // Act & Assert
    EXPECT_FLOAT_EQ(0.0f, tween.getProgress());
}

TEST_F(TweenTests, IsComplete_WhenJustCreated_ReturnsFalse)
{
    // Arrange
    Tween tween(0.0f, 100.0f, 1.0f);

    // Act & Assert
    EXPECT_FALSE(tween.isComplete());
}

TEST_F(TweenTests, Update_WithHalfDuration_SetsProgressToHalf)
{
    // Arrange
    Tween tween(0.0f, 100.0f, 1.0f);

    // Act
    tween.update(0.5f);

    // Assert
    EXPECT_FLOAT_EQ(0.5f, tween.getProgress());
}

TEST_F(TweenTests, Update_WithHalfDuration_InterpolatesValueLinearly)
{
    // Arrange
    Tween tween(0.0f, 100.0f, 1.0f, EasingType::Linear);

    // Act
    tween.update(0.5f);

    // Assert
    EXPECT_FLOAT_EQ(50.0f, tween.getValue());
}

TEST_F(TweenTests, Update_ToCompletion_SetsIsCompleteTrue)
{
    // Arrange
    Tween tween(0.0f, 100.0f, 1.0f);

    // Act
    tween.update(1.0f);

    // Assert
    EXPECT_TRUE(tween.isComplete());
}

TEST_F(TweenTests, Update_ToCompletion_SetsValueToEndValue)
{
    // Arrange
    Tween tween(0.0f, 100.0f, 1.0f);

    // Act
    tween.update(1.0f);

    // Assert
    EXPECT_FLOAT_EQ(100.0f, tween.getValue());
}

TEST_F(TweenTests, Update_BeyondDuration_ClampsToEndValue)
{
    // Arrange
    Tween tween(0.0f, 100.0f, 1.0f);

    // Act
    tween.update(2.0f);

    // Assert
    EXPECT_FLOAT_EQ(100.0f, tween.getValue());
    EXPECT_TRUE(tween.isComplete());
}

TEST_F(TweenTests, Update_CallsOnUpdateCallback)
{
    // Arrange
    Tween tween(0.0f, 100.0f, 1.0f);
    float receivedValue = -1.0f;
    tween.setOnUpdate([&receivedValue](float value) { receivedValue = value; });

    // Act
    tween.update(0.5f);

    // Assert
    EXPECT_FLOAT_EQ(50.0f, receivedValue);
}

TEST_F(TweenTests, Update_OnCompletion_CallsOnCompleteCallback)
{
    // Arrange
    Tween tween(0.0f, 100.0f, 1.0f);
    bool completeCalled = false;
    tween.setOnComplete([&completeCalled]() { completeCalled = true; });

    // Act
    tween.update(1.0f);

    // Assert
    EXPECT_TRUE(completeCalled);
}

TEST_F(TweenTests, Update_OnCompletion_CallsOnUpdateWithFinalValue)
{
    // Arrange
    Tween tween(0.0f, 100.0f, 1.0f);
    float lastValue = -1.0f;
    tween.setOnUpdate([&lastValue](float value) { lastValue = value; });

    // Act
    tween.update(1.0f);

    // Assert
    EXPECT_FLOAT_EQ(100.0f, lastValue);
}

TEST_F(TweenTests, Update_WhenAlreadyComplete_ReturnsTrue)
{
    // Arrange
    Tween tween(0.0f, 100.0f, 1.0f);
    tween.update(1.0f);

    // Act
    bool result = tween.update(0.5f);

    // Assert
    EXPECT_TRUE(result);
}

TEST_F(TweenTests, Cancel_MarksAsComplete)
{
    // Arrange
    Tween tween(0.0f, 100.0f, 1.0f);

    // Act
    tween.cancel();

    // Assert
    EXPECT_TRUE(tween.isComplete());
}

TEST_F(TweenTests, Update_ReturnsTrue_WhenComplete)
{
    // Arrange
    Tween tween(0.0f, 100.0f, 1.0f);

    // Act
    bool result = tween.update(1.0f);

    // Assert
    EXPECT_TRUE(result);
}

TEST_F(TweenTests, Update_ReturnsFalse_WhenNotComplete)
{
    // Arrange
    Tween tween(0.0f, 100.0f, 1.0f);

    // Act
    bool result = tween.update(0.5f);

    // Assert
    EXPECT_FALSE(result);
}

TEST_F(TweenTests, Update_WithEaseOutQuad_AppliesEasing)
{
    // Arrange
    Tween tween(0.0f, 100.0f, 1.0f, EasingType::EaseOutQuad);

    // Act
    tween.update(0.5f);

    // Assert
    // EaseOutQuad at t=0.5: 1 - (1 - 0.5)^2 = 1 - 0.25 = 0.75
    EXPECT_FLOAT_EQ(75.0f, tween.getValue());
}

TEST_F(TweenTests, Update_WithNegativeRange_InterpolatesCorrectly)
{
    // Arrange
    Tween tween(100.0f, 0.0f, 1.0f);

    // Act
    tween.update(0.5f);

    // Assert
    EXPECT_FLOAT_EQ(50.0f, tween.getValue());
}

TEST_F(TweenTests, Update_WithNegativeValues_InterpolatesCorrectly)
{
    // Arrange
    Tween tween(-100.0f, 100.0f, 1.0f);

    // Act
    tween.update(0.5f);

    // Assert
    EXPECT_FLOAT_EQ(0.0f, tween.getValue());
}
