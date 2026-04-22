#include <gtest/gtest.h>

#include "NullAudioManager.hpp"
#include "events/EventBus.hpp"

TEST(NullAudioManagerTests, Init_WhenCalled_ReturnsTrue)
{
    // Arrange
    EventBus eventBus;
    NullAudioManager manager(eventBus);

    // Act
    bool result = manager.init();

    // Assert
    EXPECT_TRUE(result);
}
