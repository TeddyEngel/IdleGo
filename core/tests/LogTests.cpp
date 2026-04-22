#include <gtest/gtest.h>

#include "Log.hpp"

TEST(LogTests, LogMacros_WhenCalled_CompileAndExecuteWithoutError)
{
    // Arrange
    int testValue = 42;
    const char* testString = "test";

    // Act
    LOG_INFO("Test info message: %d", testValue);
    LOG_WARN("Test warning message: %s", testString);
    LOG_ERROR("Test error message");

    // Assert
    SUCCEED();
}
