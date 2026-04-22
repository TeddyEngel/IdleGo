#include <gtest/gtest.h>

#include "net/DesktopHttpClient.hpp"

class DesktopHttpClientTests : public ::testing::Test
{
protected:
    DesktopHttpClient client;
};

TEST_F(DesktopHttpClientTests, Get_WhenCalled_InvokesCallbackWithError)
{
    // Arrange
    bool callbackInvoked = false;
    HttpResponse receivedResponse;

    // Act
    client.get("https://example.com", {}, [&](const HttpResponse& response) {
        callbackInvoked = true;
        receivedResponse = response;
    });

    // Assert
    EXPECT_TRUE(callbackInvoked);
    EXPECT_FALSE(receivedResponse.success);
    EXPECT_EQ(0, receivedResponse.statusCode);
    EXPECT_FALSE(receivedResponse.error.empty());
}

TEST_F(DesktopHttpClientTests, Post_WhenCalled_InvokesCallbackWithError)
{
    // Arrange
    bool callbackInvoked = false;
    HttpResponse receivedResponse;

    // Act
    client.post("https://example.com", "{}", {}, [&](const HttpResponse& response) {
        callbackInvoked = true;
        receivedResponse = response;
    });

    // Assert
    EXPECT_TRUE(callbackInvoked);
    EXPECT_FALSE(receivedResponse.success);
    EXPECT_EQ(0, receivedResponse.statusCode);
    EXPECT_FALSE(receivedResponse.error.empty());
}

TEST_F(DesktopHttpClientTests, Get_WithHeaders_InvokesCallbackWithError)
{
    // Arrange
    bool callbackInvoked = false;
    HttpHeaders headers = {{"Authorization", "Bearer token"}, {"Content-Type", "application/json"}};

    // Act
    client.get("https://example.com/api", headers, [&](const HttpResponse& response) {
        callbackInvoked = true;
    });

    // Assert
    EXPECT_TRUE(callbackInvoked);
}

TEST_F(DesktopHttpClientTests, Update_WhenCalled_DoesNotThrow)
{
    // Act & Assert
    EXPECT_NO_THROW(client.update(0.016f));
}
