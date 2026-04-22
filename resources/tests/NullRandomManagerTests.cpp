#include <gtest/gtest.h>

#include "NullRandomManager.hpp"

TEST(NullRandomManagerTests, Init_WhenCalled_ReturnsTrue)
{
    // Arrange
    NullRandomManager manager;

    // Act
    bool result = manager.init();

    // Assert
    EXPECT_TRUE(result);
}
