#include <gtest/gtest.h>

#include "Timer.hpp"

class TimerTests : public ::testing::Test
{
protected:
    Timer timer;
};

TEST_F(TimerTests, Constructor_WithNoArguments_CreatesCompletedTimer)
{
    // Arrange - default timer from fixture

    // Act
    float remaining = timer.getSecondsRemaining();
    bool complete = timer.isComplete();

    // Assert
    EXPECT_FLOAT_EQ(0.0f, remaining);
    EXPECT_TRUE(complete);
}

TEST_F(TimerTests, Constructor_WithDuration_SetsCorrectTime)
{
    // Arrange
    Timer timerWithDuration(5.0f);

    // Act
    float remaining = timerWithDuration.getSecondsRemaining();
    bool complete = timerWithDuration.isComplete();

    // Assert
    EXPECT_FLOAT_EQ(5.0f, remaining);
    EXPECT_FALSE(complete);
}

TEST_F(TimerTests, Init_WithDuration_SetsCorrectTime)
{
    // Arrange
    timer.init(10.0f);

    // Act
    float remaining = timer.getSecondsRemaining();
    bool complete = timer.isComplete();

    // Assert
    EXPECT_FLOAT_EQ(10.0f, remaining);
    EXPECT_FALSE(complete);
}

TEST_F(TimerTests, Update_WithDeltaTime_DecreasesRemainingTime)
{
    // Arrange
    timer.init(5.0f);

    // Act
    timer.update(1.0f);
    float remaining = timer.getSecondsRemaining();

    // Assert
    EXPECT_FLOAT_EQ(4.0f, remaining);
}

TEST_F(TimerTests, Update_WithExcessiveDelta_ClampsToZero)
{
    // Arrange
    timer.init(1.0f);

    // Act
    timer.update(5.0f);
    float remaining = timer.getSecondsRemaining();

    // Assert
    EXPECT_FLOAT_EQ(0.0f, remaining);
}

TEST_F(TimerTests, Reset_AfterUpdate_RestoresOriginalDuration)
{
    // Arrange
    timer.init(5.0f);
    timer.update(3.0f);

    // Act
    timer.reset();
    float remaining = timer.getSecondsRemaining();

    // Assert
    EXPECT_FLOAT_EQ(5.0f, remaining);
}

TEST_F(TimerTests, IsComplete_WhenTimerReachesZero_ReturnsTrue)
{
    // Arrange
    timer.init(1.0f);
    EXPECT_FALSE(timer.isComplete());

    // Act
    timer.update(1.0f);
    bool complete = timer.isComplete();

    // Assert
    EXPECT_TRUE(complete);
}

TEST_F(TimerTests, GetProgress_WhenHalfElapsed_ReturnsPointFive)
{
    // Arrange
    timer.init(10.0f);

    // Act
    timer.update(5.0f);
    float progress = timer.getProgress();

    // Assert
    EXPECT_FLOAT_EQ(0.5f, progress);
}

TEST_F(TimerTests, GetProgress_WhenFullyElapsed_ReturnsOne)
{
    // Arrange
    timer.init(10.0f);

    // Act
    timer.update(10.0f);
    float progress = timer.getProgress();

    // Assert
    EXPECT_FLOAT_EQ(1.0f, progress);
}

TEST_F(TimerTests, GetProgress_WithZeroDuration_ReturnsZero)
{
    // Arrange
    timer.init(0.0f);

    // Act
    float progress = timer.getProgress();

    // Assert
    EXPECT_FLOAT_EQ(0.0f, progress);
}

TEST_F(TimerTests, GetElapsed_AfterUpdate_ReturnsCorrectTime)
{
    // Arrange
    timer.init(10.0f);

    // Act
    timer.update(3.0f);
    float elapsed = timer.getElapsed();

    // Assert
    EXPECT_FLOAT_EQ(3.0f, elapsed);
}

TEST_F(TimerTests, SetElapsed_WithValidTime_SetsCorrectRemainingTime)
{
    // Arrange
    timer.init(10.0f);

    // Act
    timer.setElapsed(7.0f);
    float remaining = timer.getSecondsRemaining();
    float elapsed = timer.getElapsed();

    // Assert
    EXPECT_FLOAT_EQ(3.0f, remaining);
    EXPECT_FLOAT_EQ(7.0f, elapsed);
}

TEST_F(TimerTests, SetElapsed_WithExcessiveTime_ClampsRemainingToZero)
{
    // Arrange
    timer.init(5.0f);

    // Act
    timer.setElapsed(10.0f);
    float remaining = timer.getSecondsRemaining();

    // Assert
    EXPECT_FLOAT_EQ(0.0f, remaining);
}

TEST_F(TimerTests, Update_WithMultipleCalls_AccumulatesTime)
{
    // Arrange
    timer.init(10.0f);

    // Act
    timer.update(2.0f);
    timer.update(3.0f);
    timer.update(1.0f);
    float remaining = timer.getSecondsRemaining();

    // Assert
    EXPECT_FLOAT_EQ(4.0f, remaining);
}
