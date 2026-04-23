#include <gtest/gtest.h>

#include "TimeManager.hpp"

class TimeManagerTests : public ::testing::Test
{
protected:
    void SetUp() override
    {
        TimeManager::instance().setTimeScale(1.0f);
    }
};

TEST_F(TimeManagerTests, Instance_WhenCalled_ReturnsSameInstance)
{
    TimeManager& instance1 = TimeManager::instance();
    TimeManager& instance2 = TimeManager::instance();

    EXPECT_EQ(&instance1, &instance2);
}

TEST_F(TimeManagerTests, GetTimeScale_WhenDefault_ReturnsOne)
{
    EXPECT_FLOAT_EQ(1.0f, TimeManager::instance().getTimeScale());
}

TEST_F(TimeManagerTests, SetTimeScale_WhenCalled_UpdatesTimeScale)
{
    TimeManager::instance().setTimeScale(0.5f);

    EXPECT_FLOAT_EQ(0.5f, TimeManager::instance().getTimeScale());
}

TEST_F(TimeManagerTests, SetTimeScale_WhenNegative_ClampsToZero)
{
    TimeManager::instance().setTimeScale(-1.0f);

    EXPECT_FLOAT_EQ(0.0f, TimeManager::instance().getTimeScale());
}

TEST_F(TimeManagerTests, GetScaledDeltaTime_WhenScaleIsOne_ReturnsSameDeltaTime)
{
    TimeManager::instance().setTimeScale(1.0f);

    float scaled = TimeManager::instance().getScaledDeltaTime(0.016f);

    EXPECT_FLOAT_EQ(0.016f, scaled);
}

TEST_F(TimeManagerTests, GetScaledDeltaTime_WhenScaleIsHalf_ReturnsHalfDeltaTime)
{
    TimeManager::instance().setTimeScale(0.5f);

    float scaled = TimeManager::instance().getScaledDeltaTime(0.016f);

    EXPECT_FLOAT_EQ(0.008f, scaled);
}

TEST_F(TimeManagerTests, GetScaledDeltaTime_WhenScaleIsZero_ReturnsZero)
{
    TimeManager::instance().setTimeScale(0.0f);

    float scaled = TimeManager::instance().getScaledDeltaTime(0.016f);

    EXPECT_FLOAT_EQ(0.0f, scaled);
}

TEST_F(TimeManagerTests, GetUnscaledDeltaTime_WhenScaleIsHalf_ReturnsSameDeltaTime)
{
    TimeManager::instance().setTimeScale(0.5f);

    float unscaled = TimeManager::instance().getUnscaledDeltaTime(0.016f);

    EXPECT_FLOAT_EQ(0.016f, unscaled);
}

TEST_F(TimeManagerTests, IsPaused_WhenScaleIsZero_ReturnsTrue)
{
    TimeManager::instance().setTimeScale(0.0f);

    EXPECT_TRUE(TimeManager::instance().isPaused());
}

TEST_F(TimeManagerTests, IsPaused_WhenScaleIsPositive_ReturnsFalse)
{
    TimeManager::instance().setTimeScale(0.5f);

    EXPECT_FALSE(TimeManager::instance().isPaused());
}

TEST_F(TimeManagerTests, Pause_WhenCalled_SetsScaleToZero)
{
    TimeManager::instance().setTimeScale(2.0f);

    TimeManager::instance().pause();

    EXPECT_FLOAT_EQ(0.0f, TimeManager::instance().getTimeScale());
    EXPECT_TRUE(TimeManager::instance().isPaused());
}

TEST_F(TimeManagerTests, Resume_AfterPause_RestoresPreviousScale)
{
    TimeManager::instance().setTimeScale(2.0f);
    TimeManager::instance().pause();

    TimeManager::instance().resume();

    EXPECT_FLOAT_EQ(2.0f, TimeManager::instance().getTimeScale());
}

TEST_F(TimeManagerTests, Resume_WhenNotPaused_DoesNothing)
{
    TimeManager::instance().setTimeScale(0.5f);

    TimeManager::instance().resume();

    EXPECT_FLOAT_EQ(0.5f, TimeManager::instance().getTimeScale());
}

TEST_F(TimeManagerTests, Resume_AfterMultiplePauses_RestoresLastNonZeroScale)
{
    TimeManager::instance().setTimeScale(2.0f);
    TimeManager::instance().pause();
    TimeManager::instance().pause();

    TimeManager::instance().resume();

    EXPECT_FLOAT_EQ(2.0f, TimeManager::instance().getTimeScale());
}
