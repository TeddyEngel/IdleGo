#include <gtest/gtest.h>

#include "NullFontManager.hpp"

TEST(NullFontManagerTests, Init_WhenCalled_ReturnsTrue)
{
    // Arrange
    NullFontManager manager;

    // Act
    bool result = manager.init();

    // Assert
    EXPECT_TRUE(result);
}
