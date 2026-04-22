#include <gtest/gtest.h>

#include "TweenSystem.hpp"

class TweenSystemTests : public ::testing::Test
{
protected:
    void SetUp() override
    {
        TweenSystem::instance().init();
    }

    void TearDown() override
    {
        TweenSystem::instance().cancelAll();
    }
};

TEST_F(TweenSystemTests, Instance_WhenCalledTwice_ReturnsSameInstance)
{
    // Arrange & Act
    TweenSystem& first = TweenSystem::instance();
    TweenSystem& second = TweenSystem::instance();

    // Assert
    EXPECT_EQ(&first, &second);
}

TEST_F(TweenSystemTests, Create_ReturnsValidId)
{
    // Arrange & Act
    TweenId id = TweenSystem::instance().create(0.0f, 100.0f, 1.0f);

    // Assert
    EXPECT_GT(id, 0u);
}

TEST_F(TweenSystemTests, Create_MultipleTweens_ReturnsUniqueIds)
{
    // Arrange & Act
    TweenId id1 = TweenSystem::instance().create(0.0f, 100.0f, 1.0f);
    TweenId id2 = TweenSystem::instance().create(0.0f, 100.0f, 1.0f);
    TweenId id3 = TweenSystem::instance().create(0.0f, 100.0f, 1.0f);

    // Assert
    EXPECT_NE(id1, id2);
    EXPECT_NE(id2, id3);
    EXPECT_NE(id1, id3);
}

TEST_F(TweenSystemTests, IsActive_ForNewTween_ReturnsTrue)
{
    // Arrange
    TweenId id = TweenSystem::instance().create(0.0f, 100.0f, 1.0f);

    // Act & Assert
    EXPECT_TRUE(TweenSystem::instance().isActive(id));
}

TEST_F(TweenSystemTests, IsActive_ForInvalidId_ReturnsFalse)
{
    // Arrange & Act & Assert
    EXPECT_FALSE(TweenSystem::instance().isActive(99999));
}

TEST_F(TweenSystemTests, Get_ForValidId_ReturnsTween)
{
    // Arrange
    TweenId id = TweenSystem::instance().create(0.0f, 100.0f, 1.0f);

    // Act
    Tween* tween = TweenSystem::instance().get(id);

    // Assert
    EXPECT_NE(nullptr, tween);
}

TEST_F(TweenSystemTests, Get_ForInvalidId_ReturnsNull)
{
    // Arrange & Act
    Tween* tween = TweenSystem::instance().get(99999);

    // Assert
    EXPECT_EQ(nullptr, tween);
}

TEST_F(TweenSystemTests, Cancel_RemovesTween)
{
    // Arrange
    TweenId id = TweenSystem::instance().create(0.0f, 100.0f, 1.0f);

    // Act
    TweenSystem::instance().cancel(id);

    // Assert
    EXPECT_FALSE(TweenSystem::instance().isActive(id));
}

TEST_F(TweenSystemTests, CancelAll_RemovesAllTweens)
{
    // Arrange
    TweenId id1 = TweenSystem::instance().create(0.0f, 100.0f, 1.0f);
    TweenId id2 = TweenSystem::instance().create(0.0f, 100.0f, 1.0f);
    TweenId id3 = TweenSystem::instance().create(0.0f, 100.0f, 1.0f);

    // Act
    TweenSystem::instance().cancelAll();

    // Assert
    EXPECT_FALSE(TweenSystem::instance().isActive(id1));
    EXPECT_FALSE(TweenSystem::instance().isActive(id2));
    EXPECT_FALSE(TweenSystem::instance().isActive(id3));
}

TEST_F(TweenSystemTests, Update_ProgressesTweens)
{
    // Arrange
    TweenId id = TweenSystem::instance().create(0.0f, 100.0f, 1.0f);

    // Act
    TweenSystem::instance().update(0.5f);

    // Assert
    Tween* tween = TweenSystem::instance().get(id);
    EXPECT_FLOAT_EQ(0.5f, tween->getProgress());
}

TEST_F(TweenSystemTests, Update_RemovesCompletedTweens)
{
    // Arrange
    TweenId id = TweenSystem::instance().create(0.0f, 100.0f, 1.0f);

    // Act
    TweenSystem::instance().update(1.0f);

    // Assert
    EXPECT_FALSE(TweenSystem::instance().isActive(id));
}

TEST_F(TweenSystemTests, Create_WithCallbacks_CallsOnUpdate)
{
    // Arrange
    float receivedValue = -1.0f;
    TweenId id = TweenSystem::instance().create(
        0.0f, 100.0f, 1.0f,
        [&receivedValue](float value) { receivedValue = value; },
        nullptr,
        EasingType::Linear
    );

    // Act
    TweenSystem::instance().update(0.5f);

    // Assert
    EXPECT_FLOAT_EQ(50.0f, receivedValue);
}

TEST_F(TweenSystemTests, Create_WithCallbacks_CallsOnComplete)
{
    // Arrange
    bool completeCalled = false;
    TweenId id = TweenSystem::instance().create(
        0.0f, 100.0f, 1.0f,
        nullptr,
        [&completeCalled]() { completeCalled = true; },
        EasingType::Linear
    );

    // Act
    TweenSystem::instance().update(1.0f);

    // Assert
    EXPECT_TRUE(completeCalled);
}

TEST_F(TweenSystemTests, SetOnUpdate_SetsCallback)
{
    // Arrange
    TweenId id = TweenSystem::instance().create(0.0f, 100.0f, 1.0f);
    float receivedValue = -1.0f;

    // Act
    TweenSystem::instance().setOnUpdate(id, [&receivedValue](float value) { receivedValue = value; });
    TweenSystem::instance().update(0.5f);

    // Assert
    EXPECT_FLOAT_EQ(50.0f, receivedValue);
}

TEST_F(TweenSystemTests, SetOnComplete_SetsCallback)
{
    // Arrange
    TweenId id = TweenSystem::instance().create(0.0f, 100.0f, 1.0f);
    bool completeCalled = false;

    // Act
    TweenSystem::instance().setOnComplete(id, [&completeCalled]() { completeCalled = true; });
    TweenSystem::instance().update(1.0f);

    // Assert
    EXPECT_TRUE(completeCalled);
}

TEST_F(TweenSystemTests, SetOnUpdate_WithInvalidId_DoesNotCrash)
{
    // Arrange & Act & Assert - should not crash
    TweenSystem::instance().setOnUpdate(99999, [](float) {});
}

TEST_F(TweenSystemTests, SetOnComplete_WithInvalidId_DoesNotCrash)
{
    // Arrange & Act & Assert - should not crash
    TweenSystem::instance().setOnComplete(99999, []() {});
}

TEST_F(TweenSystemTests, Deinit_CancelsAllTweens)
{
    // Arrange
    TweenId id = TweenSystem::instance().create(0.0f, 100.0f, 1.0f);

    // Act
    TweenSystem::instance().deinit();

    // Assert
    EXPECT_FALSE(TweenSystem::instance().isActive(id));
}

TEST_F(TweenSystemTests, Create_WithEasing_AppliesEasingToTween)
{
    // Arrange
    TweenId id = TweenSystem::instance().create(0.0f, 100.0f, 1.0f, EasingType::EaseOutQuad);

    // Act
    TweenSystem::instance().update(0.5f);

    // Assert
    Tween* tween = TweenSystem::instance().get(id);
    EXPECT_FLOAT_EQ(75.0f, tween->getValue());
}
