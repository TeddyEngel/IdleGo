#include <gtest/gtest.h>

#include "ToastManager.hpp"
#include "TweenSystem.hpp"
#include "NullFontManager.hpp"
#include "NullWindowProvider.hpp"

class ToastManagerTests : public ::testing::Test
{
protected:
    void SetUp() override
    {
        TweenSystem::instance().init();
        manager.init();
    }

    void TearDown() override
    {
        manager.deinit();
        TweenSystem::instance().cancelAll();
    }

    NullFontManager fontManager;
    NullWindowProvider windowProvider;
    ToastManager manager{fontManager, windowProvider};
};

TEST_F(ToastManagerTests, Init_WhenCalled_ReturnsTrue)
{
    // Arrange
    NullFontManager localFontManager;
    NullWindowProvider localWindowProvider;
    ToastManager localManager(localFontManager, localWindowProvider);

    // Act
    bool result = localManager.init();

    // Assert
    EXPECT_TRUE(result);
}

TEST_F(ToastManagerTests, HasActiveToast_WhenInitialized_ReturnsFalse)
{
    // Arrange & Act & Assert
    EXPECT_FALSE(manager.hasActiveToast());
}

TEST_F(ToastManagerTests, HasActiveToast_AfterShow_ReturnsTrue)
{
    // Arrange & Act
    manager.show("Test message");

    // Assert
    EXPECT_TRUE(manager.hasActiveToast());
}

TEST_F(ToastManagerTests, Show_WithMessage_MakesToastActive)
{
    // Arrange & Act
    manager.show("Hello world");

    // Assert
    EXPECT_TRUE(manager.hasActiveToast());
}

TEST_F(ToastManagerTests, ShowInfo_MakesToastActive)
{
    // Arrange & Act
    manager.showInfo("Info message");

    // Assert
    EXPECT_TRUE(manager.hasActiveToast());
}

TEST_F(ToastManagerTests, ShowSuccess_MakesToastActive)
{
    // Arrange & Act
    manager.showSuccess("Success message");

    // Assert
    EXPECT_TRUE(manager.hasActiveToast());
}

TEST_F(ToastManagerTests, ShowWarning_MakesToastActive)
{
    // Arrange & Act
    manager.showWarning("Warning message");

    // Assert
    EXPECT_TRUE(manager.hasActiveToast());
}

TEST_F(ToastManagerTests, ShowError_MakesToastActive)
{
    // Arrange & Act
    manager.showError("Error message");

    // Assert
    EXPECT_TRUE(manager.hasActiveToast());
}

TEST_F(ToastManagerTests, ClearAll_AfterShow_RemovesActiveToast)
{
    // Arrange
    manager.show("Test message");

    // Act
    manager.clearAll();

    // Assert
    EXPECT_FALSE(manager.hasActiveToast());
}

TEST_F(ToastManagerTests, ClearAll_WithMultipleToasts_RemovesAll)
{
    // Arrange
    manager.show("First");
    manager.show("Second");
    manager.show("Third");

    // Act
    manager.clearAll();

    // Assert
    EXPECT_FALSE(manager.hasActiveToast());
}

TEST_F(ToastManagerTests, Update_DuringFadeIn_KeepsToastActive)
{
    // Arrange
    manager.show("Test message");

    // Act
    TweenSystem::instance().update(0.1f);
    manager.update(0.1f);

    // Assert
    EXPECT_TRUE(manager.hasActiveToast());
}

TEST_F(ToastManagerTests, Update_AfterFullDuration_AdvancesToNextToast)
{
    // Arrange
    manager.show("First", ToastType::Info, 1.0f);
    manager.show("Second", ToastType::Info, 1.0f);

    // Act - complete fade-in (0.2s), visible (1.0s), fade-out (0.3s)
    TweenSystem::instance().update(0.3f);
    manager.update(0.3f);
    TweenSystem::instance().update(1.1f);
    manager.update(1.1f);
    TweenSystem::instance().update(0.4f);
    manager.update(0.4f);

    // Assert - should still have active toast (the second one)
    EXPECT_TRUE(manager.hasActiveToast());
}

TEST_F(ToastManagerTests, Update_AfterAllToastsComplete_HasNoActiveToast)
{
    // Arrange
    manager.show("Only toast", ToastType::Info, 0.5f);

    // Act - complete fade-in, visible, fade-out
    TweenSystem::instance().update(0.3f);
    manager.update(0.3f);
    TweenSystem::instance().update(0.6f);
    manager.update(0.6f);
    TweenSystem::instance().update(0.4f);
    manager.update(0.4f);

    // Assert
    EXPECT_FALSE(manager.hasActiveToast());
}

TEST_F(ToastManagerTests, Show_WithCustomDuration_UsesProvidedDuration)
{
    // Arrange
    manager.show("Quick toast", ToastType::Info, 0.1f);

    // Act - fade-in complete
    TweenSystem::instance().update(0.3f);
    manager.update(0.3f);

    // Visible period (0.1s) + some buffer
    TweenSystem::instance().update(0.15f);
    manager.update(0.15f);

    // Fade-out complete
    TweenSystem::instance().update(0.4f);
    manager.update(0.4f);

    // Assert
    EXPECT_FALSE(manager.hasActiveToast());
}

TEST_F(ToastManagerTests, MultipleToasts_QueueInOrder)
{
    // Arrange & Act
    manager.show("First");
    manager.show("Second");
    manager.show("Third");

    // Assert - first toast should be active immediately
    EXPECT_TRUE(manager.hasActiveToast());

    // Complete first toast
    TweenSystem::instance().update(0.3f);
    manager.update(0.3f);
    TweenSystem::instance().update(3.1f);
    manager.update(3.1f);
    TweenSystem::instance().update(0.4f);
    manager.update(0.4f);

    // Second toast should now be active
    EXPECT_TRUE(manager.hasActiveToast());
}

TEST_F(ToastManagerTests, Deinit_ClearsAllToasts)
{
    // Arrange
    manager.show("Test");
    manager.show("Another");

    // Act
    manager.deinit();

    // Assert
    EXPECT_FALSE(manager.hasActiveToast());
}
